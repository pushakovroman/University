/**
 * @file CustomerServiceAndComms.cpp
 * @brief Реализация уведомлений, службы поддержки клиентов, отзывов и претензий по повреждению грузов.
 */

#include "CustomerServiceAndComms.h"

#include <algorithm>
#include <sstream>

// ============================================================================
// Notification
// ============================================================================

Notification::Notification(const std::string& notificationId,
                           const std::string& recipientId,
                           const std::string& channel,
                           const std::string& message,
                           int priority)
    : notificationId_(notificationId),
      recipientId_(recipientId),
      channel_(channel),
      message_(message),
      priority_(priority),
      sent_(false) {
    if (notificationId_.empty()) {
        throw InvalidLogisticsDataException("Notification ID cannot be empty", "notificationId");
    }
    if (recipientId_.empty()) {
        throw InvalidLogisticsDataException("Recipient ID cannot be empty", "recipientId");
    }
    if (channel_.empty()) {
        throw InvalidLogisticsDataException("Notification channel cannot be empty", "channel");
    }
    if (message_.empty()) {
        throw InvalidLogisticsDataException("Notification message cannot be empty", "message");
    }
    if (priority_ < 1 || priority_ > 5) {
        throw InvalidLogisticsDataException("Notification priority must be in [1, 5]", "priority");
    }
}

void Notification::dispatchNotification() {
    if (sent_) {
        throw InvalidLogisticsDataException(
            "Notification has already been dispatched: " + notificationId_, "sent");
    }
    sent_ = true;
}

void Notification::escalatePriority() {
    if (priority_ < 5) {
        ++priority_;
    }
}

std::string Notification::formatSummary() const {
    std::ostringstream oss;
    oss << "[" << notificationId_ << "] P" << priority_ << " (" << channel_ << ") -> "
        << recipientId_ << " [" << (sent_ ? "SENT" : "PENDING") << "]: " << message_;
    return oss.str();
}

// ============================================================================
// NotificationService
// ============================================================================

NotificationService::NotificationService(const std::string& serviceName, bool smsEnabled)
    : serviceName_(serviceName), queue_(), sentCount_(0), smsEnabled_(smsEnabled) {
    if (serviceName_.empty()) {
        throw InvalidLogisticsDataException("Notification service name cannot be empty",
                                            "serviceName");
    }
}

void NotificationService::enqueueOrderAlert(const ShipmentOrder& order,
                                            const std::string& text,
                                            int priority) {
    const std::string notificationId =
        "NTF-" + order.orderId() + "-" + std::to_string(queue_.size() + 1);
    const std::string channel = smsEnabled_ ? "SMS" : "Email";
    Notification notification(notificationId, order.customerId(), channel, text, priority);
    queue_.push_back(notification);
}

int NotificationService::processQueue() {
    int dispatchedThisCall = 0;
    for (Notification& notification : queue_) {
        if (!notification.isSent()) {
            notification.dispatchNotification();
            ++sentCount_;
            ++dispatchedThisCall;
        }
    }
    return dispatchedThisCall;
}

int NotificationService::countPendingNotifications() const {
    int pendingCount = 0;
    for (const Notification& notification : queue_) {
        if (!notification.isSent()) {
            ++pendingCount;
        }
    }
    return pendingCount;
}

// ============================================================================
// CustomerFeedback
// ============================================================================

CustomerFeedback::CustomerFeedback(const std::string& feedbackId,
                                   const std::string& customerId,
                                   const std::string& orderId,
                                   int rating,
                                   const std::string& comment)
    : feedbackId_(feedbackId),
      customerId_(customerId),
      orderId_(orderId),
      rating_(rating),
      comment_(comment),
      resolved_(false) {
    if (feedbackId_.empty()) {
        throw InvalidLogisticsDataException("Feedback ID cannot be empty", "feedbackId");
    }
    if (customerId_.empty()) {
        throw InvalidLogisticsDataException("Customer ID cannot be empty", "customerId");
    }
    if (orderId_.empty()) {
        throw InvalidLogisticsDataException("Order ID cannot be empty", "orderId");
    }
    if (rating_ < 1 || rating_ > 5) {
        throw InvalidLogisticsDataException("Feedback rating must be in [1, 5]", "rating");
    }
}

bool CustomerFeedback::isPositive() const {
    return rating_ >= 4;
}

void CustomerFeedback::markResolved() {
    resolved_ = true;
}

double CustomerFeedback::calculateSatisfactionImpact() const {
    return (static_cast<double>(rating_) - 3.0) * 20.0;
}

// ============================================================================
// DamageClaim
// ============================================================================

DamageClaim::DamageClaim(const std::string& claimId,
                         const std::string& orderId,
                         const std::string& cargoId,
                         double claimedAmount)
    : claimId_(claimId),
      orderId_(orderId),
      cargoId_(cargoId),
      claimedAmount_(claimedAmount),
      approvedAmount_(0.0),
      status_("OPEN") {
    if (claimId_.empty()) {
        throw InvalidLogisticsDataException("Claim ID cannot be empty", "claimId");
    }
    if (orderId_.empty()) {
        throw InvalidLogisticsDataException("Order ID cannot be empty", "orderId");
    }
    if (cargoId_.empty()) {
        throw InvalidLogisticsDataException("Cargo ID cannot be empty", "cargoId");
    }
    if (claimedAmount_ <= 0.0) {
        throw InvalidLogisticsDataException("Claimed amount must be positive", "claimedAmount");
    }
}

double DamageClaim::evaluateClaim(const Cargo& cargo, double damageRatio) {
    if (status_ == "APPROVED" || status_ == "REJECTED") {
        throw InvalidLogisticsDataException(
            "Cannot evaluate finalized damage claim: " + claimId_, "status");
    }
    if (damageRatio <= 0.0 || damageRatio > 1.0) {
        throw InvalidLogisticsDataException("Damage ratio must be in (0.0, 1.0]", "damageRatio");
    }
    if (cargo.cargoId() != cargoId_) {
        throw InvalidLogisticsDataException(
            "Cargo ID mismatch for claim " + claimId_ + ": expected " + cargoId_ + ", got " +
                cargo.cargoId(),
            "cargoId");
    }
    const double evaluatedAmount = std::min(claimedAmount_, cargo.declaredValue() * damageRatio);
    status_ = "UNDER_REVIEW";
    return evaluatedAmount;
}

void DamageClaim::approveClaim(double approvedSum) {
    if (status_ == "APPROVED" || status_ == "REJECTED") {
        throw InvalidLogisticsDataException(
            "Cannot approve finalized damage claim (" + status_ + "): " + claimId_, "status");
    }
    if (approvedSum < 0.0 || approvedSum > claimedAmount_) {
        throw InvalidLogisticsDataException(
            "Approved sum must be in [0, claimedAmount]", "approvedSum");
    }
    approvedAmount_ = approvedSum;
    status_ = "APPROVED";
}

void DamageClaim::rejectClaim() {
    if (status_ == "APPROVED" || status_ == "REJECTED") {
        throw InvalidLogisticsDataException(
            "Cannot reject finalized damage claim (" + status_ + "): " + claimId_, "status");
    }
    approvedAmount_ = 0.0;
    status_ = "REJECTED";
}

// ============================================================================
// CustomerSupportDesk
// ============================================================================

CustomerSupportDesk::CustomerSupportDesk(const std::string& deskName)
    : deskName_(deskName), feedbacks_(), claims_(), openTicketsCount_(0) {
    if (deskName_.empty()) {
        throw InvalidLogisticsDataException("Support desk name cannot be empty", "deskName");
    }
}

void CustomerSupportDesk::submitFeedback(const CustomerFeedback& feedback) {
    feedbacks_.push_back(feedback);
    if (!feedback.isResolved()) {
        ++openTicketsCount_;
    }
}

double CustomerSupportDesk::fileDamageClaim(DamageClaim claim,
                                            const Cargo& cargo,
                                            double damageRatio) {
    const double evaluatedAmount = claim.evaluateClaim(cargo, damageRatio);
    claims_.push_back(claim);
    ++openTicketsCount_;
    return evaluatedAmount;
}

double CustomerSupportDesk::calculateAverageRating() const {
    if (feedbacks_.empty()) {
        return 0.0;
    }
    double totalRating = 0.0;
    for (const CustomerFeedback& feedback : feedbacks_) {
        totalRating += static_cast<double>(feedback.rating());
    }
    return totalRating / static_cast<double>(feedbacks_.size());
}

int CustomerSupportDesk::resolveAllFeedbacks() {
    int resolvedCount = 0;
    for (CustomerFeedback& feedback : feedbacks_) {
        if (!feedback.isResolved()) {
            feedback.markResolved();
            ++resolvedCount;
            if (openTicketsCount_ > 0) {
                --openTicketsCount_;
            }
        }
    }
    return resolvedCount;
}

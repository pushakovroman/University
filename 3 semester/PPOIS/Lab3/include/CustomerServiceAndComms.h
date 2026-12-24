/**
 * @file CustomerServiceAndComms.h
 * @brief Уведомления, служба поддержки клиентов, отзывы и претензии по повреждению грузов.
 * @details Содержит 5 доменных классов: Notification, NotificationService, CustomerFeedback,
 * DamageClaim, CustomerSupportDesk.
 */

#ifndef LOGISTICS_CUSTOMER_SERVICE_AND_COMMS_H
#define LOGISTICS_CUSTOMER_SERVICE_AND_COMMS_H

#include "CargoAndCustoms.h"
#include "CustomersAndOrders.h"
#include "LogisticsExceptions.h"
#include <string>
#include <vector>

class Notification {
public:
    Notification(const std::string& notificationId,
                 const std::string& recipientId,
                 const std::string& channel,
                 const std::string& message,
                 int priority = 2);

    void dispatchNotification();
    void escalatePriority();
    std::string formatSummary() const;

    const std::string& notificationId() const noexcept { return notificationId_; }
    const std::string& recipientId() const noexcept { return recipientId_; }
    const std::string& channel() const noexcept { return channel_; }
    const std::string& message() const noexcept { return message_; }
    int priority() const noexcept { return priority_; }
    bool isSent() const noexcept { return sent_; }

private:
    std::string notificationId_;
    std::string recipientId_;
    std::string channel_;
    std::string message_;
    int priority_;
    bool sent_;
};

class NotificationService {
public:
    explicit NotificationService(const std::string& serviceName = "LogisticsNotifier",
                                 bool smsEnabled = true);

    void enqueueOrderAlert(const ShipmentOrder& order, const std::string& text, int priority = 2);
    int processQueue();
    int countPendingNotifications() const;

    const std::string& serviceName() const noexcept { return serviceName_; }
    const std::vector<Notification>& queue() const noexcept { return queue_; }
    int sentCount() const noexcept { return sentCount_; }
    bool smsEnabled() const noexcept { return smsEnabled_; }

private:
    std::string serviceName_;
    std::vector<Notification> queue_;
    int sentCount_;
    bool smsEnabled_;
};

class CustomerFeedback {
public:
    CustomerFeedback(const std::string& feedbackId,
                     const std::string& customerId,
                     const std::string& orderId,
                     int rating,
                     const std::string& comment);

    bool isPositive() const;
    void markResolved();
    double calculateSatisfactionImpact() const;

    const std::string& feedbackId() const noexcept { return feedbackId_; }
    const std::string& customerId() const noexcept { return customerId_; }
    const std::string& orderId() const noexcept { return orderId_; }
    int rating() const noexcept { return rating_; }
    const std::string& comment() const noexcept { return comment_; }
    bool isResolved() const noexcept { return resolved_; }

private:
    std::string feedbackId_;
    std::string customerId_;
    std::string orderId_;
    int rating_;
    std::string comment_;
    bool resolved_;
};

class DamageClaim {
public:
    DamageClaim(const std::string& claimId,
                const std::string& orderId,
                const std::string& cargoId,
                double claimedAmount);

    double evaluateClaim(const Cargo& cargo, double damageRatio);
    void approveClaim(double approvedSum);
    void rejectClaim();

    const std::string& claimId() const noexcept { return claimId_; }
    const std::string& orderId() const noexcept { return orderId_; }
    const std::string& cargoId() const noexcept { return cargoId_; }
    double claimedAmount() const noexcept { return claimedAmount_; }
    double approvedAmount() const noexcept { return approvedAmount_; }
    const std::string& status() const noexcept { return status_; }

private:
    std::string claimId_;
    std::string orderId_;
    std::string cargoId_;
    double claimedAmount_;
    double approvedAmount_;
    std::string status_;
};

class CustomerSupportDesk {
public:
    explicit CustomerSupportDesk(const std::string& deskName = "24/7 Logistics Support");

    void submitFeedback(const CustomerFeedback& feedback);
    double fileDamageClaim(DamageClaim claim, const Cargo& cargo, double damageRatio);
    double calculateAverageRating() const;
    int resolveAllFeedbacks();

    const std::string& deskName() const noexcept { return deskName_; }
    const std::vector<CustomerFeedback>& feedbacks() const noexcept { return feedbacks_; }
    const std::vector<DamageClaim>& claims() const noexcept { return claims_; }
    int openTicketsCount() const noexcept { return openTicketsCount_; }

private:
    std::string deskName_;
    std::vector<CustomerFeedback> feedbacks_;
    std::vector<DamageClaim> claims_;
    int openTicketsCount_;
};

#endif // LOGISTICS_CUSTOMER_SERVICE_AND_COMMS_H

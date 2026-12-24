/**
 * @file CustomersAndOrders.cpp
 * @brief Реализация клиентов, программы лояльности, заказов, расписания и трекинга.
 */

#include "CustomersAndOrders.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace {

std::string toLowerAscii(const std::string& input) {
    std::string result;
    result.reserve(input.size());
    for (char ch : input) {
        result.push_back(
            static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
    }
    return result;
}

} // namespace

// ============================================================================
// LoyaltyProgram
// ============================================================================

LoyaltyProgram::LoyaltyProgram(const std::string& programCode, int initialPoints)
    : programCode_(programCode),
      tierName_("Bronze"),
      points_(initialPoints),
      discountPercent_(0.0),
      totalOrdersCount_(0) {
    if (programCode_.empty()) {
        throw InvalidLogisticsDataException(
            "Loyalty program code must not be empty", "programCode");
    }
    if (points_ < 0) {
        throw InvalidLogisticsDataException(
            "Initial loyalty points cannot be negative", "initialPoints");
    }
    recalculateTier();
}

void LoyaltyProgram::awardPoints(double orderAmount) {
    if (orderAmount <= 0.0) {
        throw InvalidLogisticsDataException(
            "Order amount must be positive to award points", "orderAmount");
    }
    points_ += static_cast<int>(orderAmount / 10.0);
    ++totalOrdersCount_;
    recalculateTier();
}

std::string LoyaltyProgram::recalculateTier() {
    if (points_ >= 5000) {
        tierName_ = "Platinum";
        discountPercent_ = 15.0;
    } else if (points_ >= 2000) {
        tierName_ = "Gold";
        discountPercent_ = 10.0;
    } else if (points_ >= 500) {
        tierName_ = "Silver";
        discountPercent_ = 5.0;
    } else {
        tierName_ = "Bronze";
        discountPercent_ = 0.0;
    }
    return tierName_;
}

double LoyaltyProgram::calculateDiscountedPrice(double basePrice) const {
    if (basePrice < 0.0) {
        throw InvalidLogisticsDataException(
            "Base price cannot be negative", "basePrice");
    }
    return basePrice * (1.0 - discountPercent_ / 100.0);
}

double LoyaltyProgram::redeemPoints(int pointsToRedeem) {
    if (pointsToRedeem <= 0 || pointsToRedeem > points_) {
        throw InvalidLogisticsDataException(
            "Points to redeem must be in (0, points]", "pointsToRedeem");
    }
    points_ -= pointsToRedeem;
    recalculateTier();
    return static_cast<double>(pointsToRedeem) * 0.5;
}

// ============================================================================
// Customer
// ============================================================================

Customer::Customer(const std::string& customerId,
                   const std::string& companyName,
                   const std::string& contactEmail,
                   const Address& address,
                   double creditLimit,
                   const LoyaltyProgram& loyalty)
    : customerId_(customerId),
      companyName_(companyName),
      contactEmail_(contactEmail),
      address_(address),
      creditLimit_(creditLimit),
      balanceDue_(0.0),
      loyalty_(loyalty) {
    if (customerId_.empty()) {
        throw InvalidLogisticsDataException("Customer ID must not be empty", "customerId");
    }
    if (companyName_.empty()) {
        throw InvalidLogisticsDataException("Company name must not be empty", "companyName");
    }
    if (contactEmail_.empty() || contactEmail_.find('@') == std::string::npos) {
        throw InvalidLogisticsDataException(
            "Valid contact email address is required", "contactEmail");
    }
    if (creditLimit_ <= 0.0) {
        throw InvalidLogisticsDataException("Credit limit must be positive", "creditLimit");
    }
}

bool Customer::canAffordOrder(double orderCost) const {
    if (orderCost < 0.0) {
        throw InvalidLogisticsDataException("Order cost cannot be negative", "orderCost");
    }
    return (balanceDue_ + orderCost) <= creditLimit_;
}

void Customer::chargeAccount(double amount) {
    if (amount <= 0.0) {
        throw InvalidLogisticsDataException("Charge amount must be positive", "amount");
    }
    if (balanceDue_ + amount > creditLimit_) {
        throw InsufficientBudgetException(balanceDue_ + amount, creditLimit_);
    }
    balanceDue_ += amount;
}

void Customer::recordPayment(double amount) {
    if (amount <= 0.0 || amount > balanceDue_ + 1e-9) {
        throw InvalidLogisticsDataException(
            "Payment amount must be in (0, balanceDue]", "amount");
    }
    balanceDue_ -= amount;
    if (balanceDue_ < 1e-9) {
        balanceDue_ = 0.0;
    }
}

double Customer::applyLoyaltyForOrder(double baseCost) {
    if (baseCost <= 0.0) {
        throw InvalidLogisticsDataException("Base order cost must be positive", "baseCost");
    }
    const double discountedPrice = loyalty_.calculateDiscountedPrice(baseCost);
    loyalty_.awardPoints(discountedPrice);
    return discountedPrice;
}

// ============================================================================
// ShipmentOrder
// ============================================================================

ShipmentOrder::ShipmentOrder(const std::string& orderId,
                             const std::string& customerId,
                             const std::string& cargoId,
                             const Address& origin,
                             const Address& destination,
                             double quotedPrice)
    : orderId_(orderId),
      customerId_(customerId),
      cargoId_(cargoId),
      origin_(origin),
      destination_(destination),
      status_("CREATED"),
      quotedPrice_(quotedPrice),
      assignedVehicleId_(),
      assignedDriverId_() {
    if (orderId_.empty()) {
        throw InvalidLogisticsDataException("Order ID must not be empty", "orderId");
    }
    if (customerId_.empty()) {
        throw InvalidLogisticsDataException("Customer ID must not be empty", "customerId");
    }
    if (cargoId_.empty()) {
        throw InvalidLogisticsDataException("Cargo ID must not be empty", "cargoId");
    }
    if (quotedPrice_ <= 0.0) {
        throw InvalidLogisticsDataException("Quoted price must be positive", "quotedPrice");
    }
}

void ShipmentOrder::assignResources(const Vehicle& vehicle, const std::string& driverId) {
    if (status_ != "CREATED") {
        throw OrderStatusException(
            orderId_, status_, "Resources can only be assigned to CREATED orders");
    }
    if (vehicle.inMaintenance()) {
        throw MaintenanceRequiredException(vehicle.vehicleId(), vehicle.odometerKm());
    }
    if (driverId.empty()) {
        throw InvalidLogisticsDataException("Driver ID must not be empty", "driverId");
    }
    assignedVehicleId_ = vehicle.vehicleId();
    assignedDriverId_ = driverId;
    status_ = "ASSIGNED";
}

void ShipmentOrder::transitionStatus(const std::string& nextStatus) {
    const bool allowed =
        (status_ == "CREATED" && (nextStatus == "ASSIGNED" || nextStatus == "CANCELLED")) ||
        (status_ == "ASSIGNED" && (nextStatus == "IN_TRANSIT" || nextStatus == "CANCELLED")) ||
        (status_ == "IN_TRANSIT" && nextStatus == "DELIVERED");

    if (!allowed) {
        throw OrderStatusException(
            orderId_,
            status_,
            "Transition from " + status_ + " to " + nextStatus + " is not permitted");
    }
    status_ = nextStatus;
}

void ShipmentOrder::cancelOrder() {
    transitionStatus("CANCELLED");
}

double ShipmentOrder::calculateEstimatedCost(const Cargo& cargo,
                                             const Route& route,
                                             double ratePerKm) const {
    if (ratePerKm <= 0.0) {
        throw InvalidLogisticsDataException("Rate per km must be positive", "ratePerKm");
    }
    if (!route.isOpen()) {
        throw RouteUnavailableException(
            route.routeCode(), "Cannot estimate order cost on a closed route");
    }

    const double distanceKm = route.calculateTotalDistanceKm();
    double totalCost = distanceKm * ratePerKm +
                       cargo.calculateHandlingFee() +
                       route.calculateTollWithWeight(cargo.dimensions().weightKg());

    if (const auto* hazmat = dynamic_cast<const HazardousCargo*>(&cargo)) {
        totalCost += hazmat->calculateHazardSurcharge(distanceKm);
    }

    return totalCost;
}

// ============================================================================
// DeliverySchedule
// ============================================================================

DeliverySchedule::DeliverySchedule(const std::string& scheduleId,
                                   int maxDailyOrders,
                                   const std::string& operatingDate)
    : scheduleId_(scheduleId),
      activeOrders_(),
      maxDailyOrders_(maxDailyOrders),
      operatingDate_(operatingDate) {
    if (scheduleId_.empty()) {
        throw InvalidLogisticsDataException("Schedule ID must not be empty", "scheduleId");
    }
    if (maxDailyOrders_ <= 0) {
        throw InvalidLogisticsDataException(
            "Max daily orders must be positive", "maxDailyOrders");
    }
    if (operatingDate_.empty()) {
        throw InvalidLogisticsDataException(
            "Operating date must not be empty", "operatingDate");
    }
}

void DeliverySchedule::scheduleOrder(const ShipmentOrder& order) {
    if (static_cast<int>(activeOrders_.size()) >= maxDailyOrders_) {
        throw OrderStatusException(
            order.orderId(), order.status(), "Daily schedule capacity reached");
    }
    activeOrders_.push_back(order);
}

ShipmentOrder& DeliverySchedule::findOrderById(const std::string& orderId) {
    for (auto& order : activeOrders_) {
        if (order.orderId() == orderId) {
            return order;
        }
    }
    throw OrderStatusException(orderId, "NOT_FOUND", "Order not found in schedule");
}

const ShipmentOrder& DeliverySchedule::findOrderById(const std::string& orderId) const {
    for (const auto& order : activeOrders_) {
        if (order.orderId() == orderId) {
            return order;
        }
    }
    throw OrderStatusException(orderId, "NOT_FOUND", "Order not found in schedule");
}

void DeliverySchedule::updateOrderStatus(const std::string& orderId,
                                         const std::string& nextStatus) {
    ShipmentOrder& order = findOrderById(orderId);
    order.transitionStatus(nextStatus);
}

int DeliverySchedule::countOrdersByStatus(const std::string& status) const {
    int count = 0;
    for (const auto& order : activeOrders_) {
        if (order.status() == status) {
            ++count;
        }
    }
    return count;
}

// ============================================================================
// TrackingEvent
// ============================================================================

TrackingEvent::TrackingEvent(const std::string& eventId,
                             const std::string& orderId,
                             const std::string& locationName,
                             double timestampHour,
                             const std::string& statusNote,
                             const GeoCoordinate& position)
    : eventId_(eventId),
      orderId_(orderId),
      locationName_(locationName),
      timestampHour_(timestampHour),
      statusNote_(statusNote),
      position_(position) {
    if (eventId_.empty()) {
        throw InvalidLogisticsDataException("Event ID must not be empty", "eventId");
    }
    if (orderId_.empty()) {
        throw InvalidLogisticsDataException("Order ID must not be empty", "orderId");
    }
    if (locationName_.empty()) {
        throw InvalidLogisticsDataException(
            "Location name must not be empty", "locationName");
    }
    if (timestampHour_ < 0.0) {
        throw InvalidLogisticsDataException(
            "Timestamp hour cannot be negative", "timestampHour");
    }
    if (statusNote_.empty()) {
        throw InvalidLogisticsDataException("Status note must not be empty", "statusNote");
    }
}

std::string TrackingEvent::formatEventLog() const {
    std::ostringstream oss;
    oss << "[" << eventId_ << " | Order " << orderId_ << " | t="
        << std::fixed << std::setprecision(2) << timestampHour_ << "h] "
        << locationName_ << ": " << statusNote_;
    return oss.str();
}

bool TrackingEvent::isDelayEvent() const {
    return toLowerAscii(statusNote_).find("delay") != std::string::npos;
}

double TrackingEvent::distanceFromOriginKm(const GeoCoordinate& originCoords) const {
    return position_.distanceToKm(originCoords);
}

// ============================================================================
// ShipmentTracker
// ============================================================================

ShipmentTracker::ShipmentTracker(const std::string& trackerSystemId,
                                 const std::string& activeOrderId)
    : trackerSystemId_(trackerSystemId),
      events_(),
      activeOrderId_(activeOrderId),
      lastKnownProgressPercent_(0.0) {
    if (trackerSystemId_.empty()) {
        throw InvalidLogisticsDataException(
            "Tracker system ID must not be empty", "trackerSystemId");
    }
}

void ShipmentTracker::recordEvent(const TrackingEvent& event) {
    if (activeOrderId_.empty()) {
        activeOrderId_ = event.orderId();
    }
    events_.push_back(event);
}

double ShipmentTracker::updateProgressFromGPS(const GPSTracker& gps, const Route& route) {
    if (!gps.signalActive()) {
        throw InvalidLogisticsDataException("GPS tracker signal is inactive", "gps");
    }
    const double totalDistanceKm = route.calculateTotalDistanceKm();
    if (totalDistanceKm <= 0.0) {
        throw InvalidLogisticsDataException(
            "Route total distance must be positive", "route");
    }
    const double remainingKm = gps.distanceToDestinationKm(route.destination());
    const double rawProgress = ((totalDistanceKm - remainingKm) / totalDistanceKm) * 100.0;
    lastKnownProgressPercent_ = std::clamp(rawProgress, 0.0, 100.0);
    return lastKnownProgressPercent_;
}

std::vector<TrackingEvent> ShipmentTracker::getOrderTimeline(const std::string& orderId) const {
    std::vector<TrackingEvent> timeline;
    for (const auto& event : events_) {
        if (event.orderId() == orderId) {
            timeline.push_back(event);
        }
    }
    std::stable_sort(timeline.begin(), timeline.end(),
                     [](const TrackingEvent& a, const TrackingEvent& b) {
                         return a.timestampHour() < b.timestampHour();
                     });
    return timeline;
}

bool ShipmentTracker::hasDeliveryCompleted(const std::string& orderId) const {
    for (const auto& event : events_) {
        if (event.orderId() == orderId &&
            toLowerAscii(event.statusNote()).find("delivered") != std::string::npos) {
            return true;
        }
    }
    return false;
}

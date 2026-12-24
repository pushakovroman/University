/**
 * @file CustomersAndOrders.h
 * @brief Клиенты, программа лояльности, заказы, расписание доставки и трекинг отправлений.
 * @details Содержит 6 доменных классов: LoyaltyProgram, Customer, ShipmentOrder,
 * DeliverySchedule, TrackingEvent, ShipmentTracker.
 */

#ifndef LOGISTICS_CUSTOMERS_AND_ORDERS_H
#define LOGISTICS_CUSTOMERS_AND_ORDERS_H

#include "CargoAndCustoms.h"
#include "FleetAndVehicles.h"
#include "GeoAndRouting.h"
#include "LogisticsExceptions.h"
#include <string>
#include <vector>

class LoyaltyProgram {
public:
    explicit LoyaltyProgram(const std::string& programCode = "LOYAL-STD",
                            int initialPoints = 0);

    void awardPoints(double orderAmount);
    std::string recalculateTier();
    double calculateDiscountedPrice(double basePrice) const;
    double redeemPoints(int pointsToRedeem);

    const std::string& programCode() const noexcept { return programCode_; }
    const std::string& tierName() const noexcept { return tierName_; }
    int points() const noexcept { return points_; }
    double discountPercent() const noexcept { return discountPercent_; }
    int totalOrdersCount() const noexcept { return totalOrdersCount_; }

private:
    std::string programCode_;
    std::string tierName_;
    int points_;
    double discountPercent_;
    int totalOrdersCount_;
};

class Customer {
public:
    Customer(const std::string& customerId,
             const std::string& companyName,
             const std::string& contactEmail,
             const Address& address,
             double creditLimit = 50000.0,
             const LoyaltyProgram& loyalty = LoyaltyProgram());

    bool canAffordOrder(double orderCost) const;
    void chargeAccount(double amount);
    void recordPayment(double amount);
    double applyLoyaltyForOrder(double baseCost);

    const std::string& customerId() const noexcept { return customerId_; }
    const std::string& companyName() const noexcept { return companyName_; }
    const std::string& contactEmail() const noexcept { return contactEmail_; }
    const Address& address() const noexcept { return address_; }
    double creditLimit() const noexcept { return creditLimit_; }
    double balanceDue() const noexcept { return balanceDue_; }
    const LoyaltyProgram& loyalty() const noexcept { return loyalty_; }

private:
    std::string customerId_;
    std::string companyName_;
    std::string contactEmail_;
    Address address_;
    double creditLimit_;
    double balanceDue_;
    LoyaltyProgram loyalty_;
};

class ShipmentOrder {
public:
    ShipmentOrder(const std::string& orderId,
                  const std::string& customerId,
                  const std::string& cargoId,
                  const Address& origin,
                  const Address& destination,
                  double quotedPrice);

    void assignResources(const Vehicle& vehicle, const std::string& driverId);
    void transitionStatus(const std::string& nextStatus);
    void cancelOrder();
    double calculateEstimatedCost(const Cargo& cargo, const Route& route, double ratePerKm) const;

    const std::string& orderId() const noexcept { return orderId_; }
    const std::string& customerId() const noexcept { return customerId_; }
    const std::string& cargoId() const noexcept { return cargoId_; }
    const Address& origin() const noexcept { return origin_; }
    const Address& destination() const noexcept { return destination_; }
    const std::string& status() const noexcept { return status_; }
    double quotedPrice() const noexcept { return quotedPrice_; }
    const std::string& assignedVehicleId() const noexcept { return assignedVehicleId_; }
    const std::string& assignedDriverId() const noexcept { return assignedDriverId_; }

private:
    std::string orderId_;
    std::string customerId_;
    std::string cargoId_;
    Address origin_;
    Address destination_;
    std::string status_;
    double quotedPrice_;
    std::string assignedVehicleId_;
    std::string assignedDriverId_;
};

class DeliverySchedule {
public:
    DeliverySchedule(const std::string& scheduleId = "SCHED-001",
                     int maxDailyOrders = 50,
                     const std::string& operatingDate = "2026-05-15");

    void scheduleOrder(const ShipmentOrder& order);
    ShipmentOrder& findOrderById(const std::string& orderId);
    const ShipmentOrder& findOrderById(const std::string& orderId) const;
    void updateOrderStatus(const std::string& orderId, const std::string& nextStatus);
    int countOrdersByStatus(const std::string& status) const;

    const std::string& scheduleId() const noexcept { return scheduleId_; }
    const std::vector<ShipmentOrder>& activeOrders() const noexcept { return activeOrders_; }
    int maxDailyOrders() const noexcept { return maxDailyOrders_; }
    const std::string& operatingDate() const noexcept { return operatingDate_; }

private:
    std::string scheduleId_;
    std::vector<ShipmentOrder> activeOrders_;
    int maxDailyOrders_;
    std::string operatingDate_;
};

class TrackingEvent {
public:
    TrackingEvent(const std::string& eventId,
                  const std::string& orderId,
                  const std::string& locationName,
                  double timestampHour,
                  const std::string& statusNote,
                  const GeoCoordinate& position = GeoCoordinate());

    std::string formatEventLog() const;
    bool isDelayEvent() const;
    double distanceFromOriginKm(const GeoCoordinate& originCoords) const;

    const std::string& eventId() const noexcept { return eventId_; }
    const std::string& orderId() const noexcept { return orderId_; }
    const std::string& locationName() const noexcept { return locationName_; }
    double timestampHour() const noexcept { return timestampHour_; }
    const std::string& statusNote() const noexcept { return statusNote_; }
    const GeoCoordinate& position() const noexcept { return position_; }

private:
    std::string eventId_;
    std::string orderId_;
    std::string locationName_;
    double timestampHour_;
    std::string statusNote_;
    GeoCoordinate position_;
};

class ShipmentTracker {
public:
    explicit ShipmentTracker(const std::string& trackerSystemId = "TRACK-SYS-1",
                             const std::string& activeOrderId = "");

    void recordEvent(const TrackingEvent& event);
    double updateProgressFromGPS(const GPSTracker& gps, const Route& route);
    std::vector<TrackingEvent> getOrderTimeline(const std::string& orderId) const;
    bool hasDeliveryCompleted(const std::string& orderId) const;

    const std::string& trackerSystemId() const noexcept { return trackerSystemId_; }
    const std::vector<TrackingEvent>& events() const noexcept { return events_; }
    const std::string& activeOrderId() const noexcept { return activeOrderId_; }
    double lastKnownProgressPercent() const noexcept { return lastKnownProgressPercent_; }

private:
    std::string trackerSystemId_;
    std::vector<TrackingEvent> events_;
    std::string activeOrderId_;
    double lastKnownProgressPercent_;
};

#endif // LOGISTICS_CUSTOMERS_AND_ORDERS_H

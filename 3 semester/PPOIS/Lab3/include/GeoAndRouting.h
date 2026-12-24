/**
 * @file GeoAndRouting.h
 * @brief Географические координаты, адреса, контрольные точки, трафик, маршруты и GPS-трекеры.
 * @details Содержит 6 доменных классов: GeoCoordinate, Address, Waypoint, TrafficMonitor, Route, GPSTracker.
 */

#ifndef LOGISTICS_GEO_AND_ROUTING_H
#define LOGISTICS_GEO_AND_ROUTING_H

#include "LogisticsExceptions.h"
#include <string>
#include <vector>

class GeoCoordinate {
public:
    GeoCoordinate(double latitude = 53.9006,
                  double longitude = 27.5590,
                  double elevationMeters = 200.0,
                  const std::string& regionCode = "BY-HM");

    double distanceToKm(const GeoCoordinate& other) const;
    bool isWithinRadiusKm(const GeoCoordinate& center, double radiusKm) const;
    double calculateBearingDegrees(const GeoCoordinate& destination) const;

    double latitude() const noexcept { return latitude_; }
    double longitude() const noexcept { return longitude_; }
    double elevationMeters() const noexcept { return elevationMeters_; }
    const std::string& regionCode() const noexcept { return regionCode_; }

private:
    double latitude_;
    double longitude_;
    double elevationMeters_;
    std::string regionCode_;
};

class Address {
public:
    Address(const std::string& country = "Belarus",
            const std::string& city = "Minsk",
            const std::string& street = "Nezavisimosti Ave 1",
            const std::string& postalCode = "220000",
            const GeoCoordinate& coordinates = GeoCoordinate());

    bool isInternationalRelativeTo(const Address& other) const;
    std::string formatFullAddress() const;
    double distanceToAddressKm(const Address& other) const;

    const std::string& country() const noexcept { return country_; }
    const std::string& city() const noexcept { return city_; }
    const std::string& street() const noexcept { return street_; }
    const std::string& postalCode() const noexcept { return postalCode_; }
    const GeoCoordinate& coordinates() const noexcept { return coordinates_; }

private:
    std::string country_;
    std::string city_;
    std::string street_;
    std::string postalCode_;
    GeoCoordinate coordinates_;
};

class Waypoint {
public:
    Waypoint(const std::string& waypointId,
             const std::string& name,
             const Address& address,
             double plannedArrivalHour,
             bool isMandatoryStop = true);

    void markVisited(double actualArrivalHour);
    double calculateDelayHours(double currentHour) const;
    bool requiresCustomsCheck(const Address& originAddress) const;

    const std::string& waypointId() const noexcept { return waypointId_; }
    const std::string& name() const noexcept { return name_; }
    const Address& address() const noexcept { return address_; }
    double plannedArrivalHour() const noexcept { return plannedArrivalHour_; }
    bool isMandatoryStop() const noexcept { return isMandatoryStop_; }
    bool isVisited() const noexcept { return visited_; }

private:
    std::string waypointId_;
    std::string name_;
    Address address_;
    double plannedArrivalHour_;
    bool isMandatoryStop_;
    bool visited_;
};

class TrafficMonitor {
public:
    TrafficMonitor(const std::string& corridorName = "M1-E30",
                   double congestionFactor = 1.0,
                   double averageSpeedKmh = 75.0);

    void reportIncident(double severityMultiplier, double currentHour);
    void clearIncident(double currentHour);
    double estimateTravelTimeHours(double distanceKm) const;

    const std::string& corridorName() const noexcept { return corridorName_; }
    double congestionFactor() const noexcept { return congestionFactor_; }
    double averageSpeedKmh() const noexcept { return averageSpeedKmh_; }
    bool incidentActive() const noexcept { return incidentActive_; }
    double lastUpdatedHour() const noexcept { return lastUpdatedHour_; }

private:
    std::string corridorName_;
    double congestionFactor_;
    double averageSpeedKmh_;
    bool incidentActive_;
    double lastUpdatedHour_;
};

class Route {
public:
    Route(const std::string& routeCode,
          const Address& origin,
          const Address& destination,
          double baseDistanceKm,
          double tollCost = 0.0,
          bool isOpen = true);

    void addWaypoint(const Waypoint& waypoint);
    double calculateTotalDistanceKm() const;
    double estimateDurationHours(const TrafficMonitor& monitor) const;
    double calculateTollWithWeight(double vehicleGrossWeightKg) const;
    void closeRoute();
    void reopenRoute();

    const std::string& routeCode() const noexcept { return routeCode_; }
    const Address& origin() const noexcept { return origin_; }
    const Address& destination() const noexcept { return destination_; }
    const std::vector<Waypoint>& waypoints() const noexcept { return waypoints_; }
    double distanceKm() const noexcept { return distanceKm_; }
    double tollCost() const noexcept { return tollCost_; }
    bool isOpen() const noexcept { return isOpen_; }

private:
    std::string routeCode_;
    Address origin_;
    Address destination_;
    std::vector<Waypoint> waypoints_;
    double distanceKm_;
    double tollCost_;
    bool isOpen_;
};

class GPSTracker {
public:
    GPSTracker(const std::string& trackerId,
               const GeoCoordinate& initialPosition = GeoCoordinate(),
               double batteryPercent = 100.0);

    void updateTelemetry(const GeoCoordinate& newPosition, double currentSpeedKmh);
    void consumeBattery(double hoursActive);
    double distanceToDestinationKm(const Address& destination) const;
    bool isSpeeding(double speedLimitKmh) const;

    const std::string& trackerId() const noexcept { return trackerId_; }
    const GeoCoordinate& currentPosition() const noexcept { return currentPosition_; }
    double speedKmh() const noexcept { return speedKmh_; }
    double batteryPercent() const noexcept { return batteryPercent_; }
    bool signalActive() const noexcept { return signalActive_; }

private:
    std::string trackerId_;
    GeoCoordinate currentPosition_;
    double speedKmh_;
    double batteryPercent_;
    bool signalActive_;
};

#endif // LOGISTICS_GEO_AND_ROUTING_H

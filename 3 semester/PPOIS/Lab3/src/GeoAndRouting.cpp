/**
 * @file GeoAndRouting.cpp
 * @brief Реализация классов географии, адресов, контрольных точек, трафика, маршрутов и GPS-трекеров.
 */

#include "GeoAndRouting.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kEarthRadiusKm = 6371.0;
constexpr double kGpsBatteryDrainPerHour = 2.5;
constexpr double kHeavyVehicleWeightThresholdKg = 12000.0;

double toRadians(double degrees) noexcept {
    return degrees * (kPi / 180.0);
}

} // namespace

// ============================================================================
// GeoCoordinate
// ============================================================================

GeoCoordinate::GeoCoordinate(double latitude,
                             double longitude,
                             double elevationMeters,
                             const std::string& regionCode)
    : latitude_(latitude),
      longitude_(longitude),
      elevationMeters_(elevationMeters),
      regionCode_(regionCode) {
    if (!std::isfinite(latitude) || latitude < -90.0 || latitude > 90.0) {
        throw InvalidLogisticsDataException("Latitude must be within [-90, 90] degrees", "latitude");
    }
    if (!std::isfinite(longitude) || longitude < -180.0 || longitude > 180.0) {
        throw InvalidLogisticsDataException("Longitude must be within [-180, 180] degrees", "longitude");
    }
    if (!std::isfinite(elevationMeters)) {
        throw InvalidLogisticsDataException("Elevation must be a finite number", "elevationMeters");
    }
    if (regionCode.empty()) {
        throw InvalidLogisticsDataException("Region code cannot be empty", "regionCode");
    }
}

double GeoCoordinate::distanceToKm(const GeoCoordinate& other) const {
    const double lat1 = toRadians(latitude_);
    const double lat2 = toRadians(other.latitude_);
    const double dLat = toRadians(other.latitude_ - latitude_);
    const double dLon = toRadians(other.longitude_ - longitude_);

    const double sinHalfLat = std::sin(dLat / 2.0);
    const double sinHalfLon = std::sin(dLon / 2.0);

    const double a = sinHalfLat * sinHalfLat +
                     std::cos(lat1) * std::cos(lat2) * sinHalfLon * sinHalfLon;
    const double clampedA = std::clamp(a, 0.0, 1.0);
    const double centralAngle = 2.0 * std::atan2(std::sqrt(clampedA), std::sqrt(1.0 - clampedA));
    return kEarthRadiusKm * centralAngle;
}

bool GeoCoordinate::isWithinRadiusKm(const GeoCoordinate& center, double radiusKm) const {
    if (!std::isfinite(radiusKm) || radiusKm < 0.0) {
        throw InvalidLogisticsDataException("Radius must be non-negative", "radiusKm");
    }
    return distanceToKm(center) <= radiusKm;
}

double GeoCoordinate::calculateBearingDegrees(const GeoCoordinate& destination) const {
    const double lat1 = toRadians(latitude_);
    const double lat2 = toRadians(destination.latitude_);
    const double dLon = toRadians(destination.longitude_ - longitude_);

    const double y = std::sin(dLon) * std::cos(lat2);
    const double x = std::cos(lat1) * std::sin(lat2) -
                     std::sin(lat1) * std::cos(lat2) * std::cos(dLon);

    double bearing = std::atan2(y, x) * (180.0 / kPi);
    bearing = std::fmod(bearing + 360.0, 360.0);
    if (bearing < 0.0 || bearing >= 360.0) {
        bearing = 0.0;
    }
    return bearing;
}

// ============================================================================
// Address
// ============================================================================

Address::Address(const std::string& country,
                 const std::string& city,
                 const std::string& street,
                 const std::string& postalCode,
                 const GeoCoordinate& coordinates)
    : country_(country),
      city_(city),
      street_(street),
      postalCode_(postalCode),
      coordinates_(coordinates) {
    if (country.empty()) {
        throw InvalidLogisticsDataException("Country cannot be empty", "country");
    }
    if (city.empty()) {
        throw InvalidLogisticsDataException("City cannot be empty", "city");
    }
    if (street.empty()) {
        throw InvalidLogisticsDataException("Street cannot be empty", "street");
    }
    if (postalCode.empty()) {
        throw InvalidLogisticsDataException("Postal code cannot be empty", "postalCode");
    }
}

bool Address::isInternationalRelativeTo(const Address& other) const {
    return country_ != other.country_;
}

std::string Address::formatFullAddress() const {
    return postalCode_ + ", " + country_ + ", " + city_ + ", " + street_;
}

double Address::distanceToAddressKm(const Address& other) const {
    return coordinates_.distanceToKm(other.coordinates_);
}

// ============================================================================
// Waypoint
// ============================================================================

Waypoint::Waypoint(const std::string& waypointId,
                   const std::string& name,
                   const Address& address,
                   double plannedArrivalHour,
                   bool isMandatoryStop)
    : waypointId_(waypointId),
      name_(name),
      address_(address),
      plannedArrivalHour_(plannedArrivalHour),
      isMandatoryStop_(isMandatoryStop),
      visited_(false) {
    if (waypointId.empty()) {
        throw InvalidLogisticsDataException("Waypoint ID cannot be empty", "waypointId");
    }
    if (name.empty()) {
        throw InvalidLogisticsDataException("Waypoint name cannot be empty", "name");
    }
    if (!std::isfinite(plannedArrivalHour) || plannedArrivalHour < 0.0) {
        throw InvalidLogisticsDataException("Planned arrival hour cannot be negative", "plannedArrivalHour");
    }
}

void Waypoint::markVisited(double actualArrivalHour) {
    if (!std::isfinite(actualArrivalHour) || actualArrivalHour < 0.0) {
        throw InvalidLogisticsDataException("Actual arrival hour cannot be negative", "actualArrivalHour");
    }
    visited_ = true;
}

double Waypoint::calculateDelayHours(double currentHour) const {
    if (!std::isfinite(currentHour) || currentHour < 0.0) {
        throw InvalidLogisticsDataException("Current hour cannot be negative", "currentHour");
    }
    if (visited_) {
        return 0.0;
    }
    return std::max(0.0, currentHour - plannedArrivalHour_);
}

bool Waypoint::requiresCustomsCheck(const Address& originAddress) const {
    return address_.isInternationalRelativeTo(originAddress);
}

// ============================================================================
// TrafficMonitor
// ============================================================================

TrafficMonitor::TrafficMonitor(const std::string& corridorName,
                               double congestionFactor,
                               double averageSpeedKmh)
    : corridorName_(corridorName),
      congestionFactor_(congestionFactor),
      averageSpeedKmh_(averageSpeedKmh),
      incidentActive_(false),
      lastUpdatedHour_(0.0) {
    if (corridorName.empty()) {
        throw InvalidLogisticsDataException("Corridor name cannot be empty", "corridorName");
    }
    if (!std::isfinite(congestionFactor) || congestionFactor < 1.0) {
        throw InvalidLogisticsDataException("Congestion factor must be >= 1.0", "congestionFactor");
    }
    if (!std::isfinite(averageSpeedKmh) || averageSpeedKmh <= 0.0) {
        throw InvalidLogisticsDataException("Average speed must be positive", "averageSpeedKmh");
    }
}

void TrafficMonitor::reportIncident(double severityMultiplier, double currentHour) {
    if (!std::isfinite(severityMultiplier) || severityMultiplier <= 1.0) {
        throw InvalidLogisticsDataException("Severity multiplier must be > 1.0", "severityMultiplier");
    }
    if (!std::isfinite(currentHour) || currentHour < 0.0) {
        throw InvalidLogisticsDataException("Current hour cannot be negative", "currentHour");
    }
    congestionFactor_ *= severityMultiplier;
    incidentActive_ = true;
    lastUpdatedHour_ = currentHour;
}

void TrafficMonitor::clearIncident(double currentHour) {
    if (!std::isfinite(currentHour) || currentHour < 0.0) {
        throw InvalidLogisticsDataException("Current hour cannot be negative", "currentHour");
    }
    congestionFactor_ = 1.0;
    incidentActive_ = false;
    lastUpdatedHour_ = currentHour;
}

double TrafficMonitor::estimateTravelTimeHours(double distanceKm) const {
    if (!std::isfinite(distanceKm) || distanceKm < 0.0) {
        throw InvalidLogisticsDataException("Distance cannot be negative", "distanceKm");
    }
    return (distanceKm / averageSpeedKmh_) * congestionFactor_;
}

// ============================================================================
// Route
// ============================================================================

Route::Route(const std::string& routeCode,
             const Address& origin,
             const Address& destination,
             double baseDistanceKm,
             double tollCost,
             bool isOpen)
    : routeCode_(routeCode),
      origin_(origin),
      destination_(destination),
      waypoints_(),
      distanceKm_(baseDistanceKm),
      tollCost_(tollCost),
      isOpen_(isOpen) {
    if (routeCode.empty()) {
        throw InvalidLogisticsDataException("Route code cannot be empty", "routeCode");
    }
    if (!std::isfinite(baseDistanceKm) || baseDistanceKm <= 0.0) {
        throw InvalidLogisticsDataException("Base distance must be positive", "baseDistanceKm");
    }
    if (!std::isfinite(tollCost) || tollCost < 0.0) {
        throw InvalidLogisticsDataException("Toll cost cannot be negative", "tollCost");
    }
}

void Route::addWaypoint(const Waypoint& waypoint) {
    waypoints_.push_back(waypoint);
}

double Route::calculateTotalDistanceKm() const {
    if (waypoints_.empty()) {
        return distanceKm_;
    }

    double segmentSum = 0.0;
    const Address* previous = &origin_;
    for (const Waypoint& wp : waypoints_) {
        segmentSum += previous->distanceToAddressKm(wp.address());
        previous = &wp.address();
    }
    segmentSum += previous->distanceToAddressKm(destination_);

    return std::max(distanceKm_, segmentSum);
}

double Route::estimateDurationHours(const TrafficMonitor& monitor) const {
    if (!isOpen_) {
        throw RouteUnavailableException(routeCode_, "Route is currently closed");
    }
    return monitor.estimateTravelTimeHours(calculateTotalDistanceKm());
}

double Route::calculateTollWithWeight(double vehicleGrossWeightKg) const {
    if (!std::isfinite(vehicleGrossWeightKg) || vehicleGrossWeightKg <= 0.0) {
        throw InvalidLogisticsDataException("Vehicle gross weight must be positive", "vehicleGrossWeightKg");
    }
    if (vehicleGrossWeightKg <= kHeavyVehicleWeightThresholdKg) {
        return tollCost_;
    }
    const double excessTons = (vehicleGrossWeightKg - kHeavyVehicleWeightThresholdKg) / 1000.0;
    const double heavyMultiplier = 1.25 + excessTons * 0.02;
    return tollCost_ * heavyMultiplier;
}

void Route::closeRoute() {
    isOpen_ = false;
}

void Route::reopenRoute() {
    isOpen_ = true;
}

// ============================================================================
// GPSTracker
// ============================================================================

GPSTracker::GPSTracker(const std::string& trackerId,
                       const GeoCoordinate& initialPosition,
                       double batteryPercent)
    : trackerId_(trackerId),
      currentPosition_(initialPosition),
      speedKmh_(0.0),
      batteryPercent_(batteryPercent),
      signalActive_(batteryPercent > 0.0) {
    if (trackerId.empty()) {
        throw InvalidLogisticsDataException("Tracker ID cannot be empty", "trackerId");
    }
    if (!std::isfinite(batteryPercent) || batteryPercent < 0.0 || batteryPercent > 100.0) {
        throw InvalidLogisticsDataException("Battery percent must be within [0, 100]", "batteryPercent");
    }
}

void GPSTracker::updateTelemetry(const GeoCoordinate& newPosition, double currentSpeedKmh) {
    if (!std::isfinite(currentSpeedKmh) || currentSpeedKmh < 0.0) {
        throw InvalidLogisticsDataException("Speed cannot be negative", "currentSpeedKmh");
    }
    if (!signalActive_ || batteryPercent_ <= 0.0) {
        throw InvalidLogisticsDataException("GPS signal is inactive due to depleted battery", "signalActive");
    }
    currentPosition_ = newPosition;
    speedKmh_ = currentSpeedKmh;
}

void GPSTracker::consumeBattery(double hoursActive) {
    if (!std::isfinite(hoursActive) || hoursActive < 0.0) {
        throw InvalidLogisticsDataException("Active hours cannot be negative", "hoursActive");
    }
    batteryPercent_ = std::max(0.0, batteryPercent_ - hoursActive * kGpsBatteryDrainPerHour);
    if (batteryPercent_ <= 0.0) {
        batteryPercent_ = 0.0;
        signalActive_ = false;
    }
}

double GPSTracker::distanceToDestinationKm(const Address& destination) const {
    return currentPosition_.distanceToKm(destination.coordinates());
}

bool GPSTracker::isSpeeding(double speedLimitKmh) const {
    if (!std::isfinite(speedLimitKmh) || speedLimitKmh <= 0.0) {
        throw InvalidLogisticsDataException("Speed limit must be positive", "speedLimitKmh");
    }
    return speedKmh_ > speedLimitKmh;
}

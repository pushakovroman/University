/**
 * @file FleetAndVehicles.cpp
 * @brief Реализация классов транспортных средств, прицепов и автопарка.
 */

#include "FleetAndVehicles.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr double kDefaultMaintenanceIntervalKm = 15000.0;
constexpr double kTruckTrailerFuelMultiplier = 1.15;
constexpr double kReeferCoolingFuelMultiplier = 1.12;
constexpr double kVanUrbanFuelMultiplier = 1.08;

} // namespace

// ============================================================================
// Vehicle
// ============================================================================

Vehicle::Vehicle(const std::string& vehicleId,
                 const std::string& licensePlate,
                 double maxPayloadKg,
                 double fuelCapacityLiters,
                 double fuelConsumptionPer100Km,
                 double odometerKm,
                 bool inMaintenance)
    : vehicleId_(vehicleId),
      licensePlate_(licensePlate),
      maxPayloadKg_(maxPayloadKg),
      currentLoadKg_(0.0),
      fuelCapacityLiters_(fuelCapacityLiters),
      currentFuelLiters_(fuelCapacityLiters),
      fuelConsumptionPer100Km_(fuelConsumptionPer100Km),
      odometerKm_(odometerKm),
      lastServiceOdometerKm_(0.0),
      inMaintenance_(inMaintenance) {
    if (vehicleId.empty()) {
        throw InvalidLogisticsDataException("Vehicle ID cannot be empty", "vehicleId");
    }
    if (licensePlate.empty()) {
        throw InvalidLogisticsDataException("License plate cannot be empty", "licensePlate");
    }
    if (!std::isfinite(maxPayloadKg) || maxPayloadKg <= 0.0) {
        throw InvalidLogisticsDataException("Max payload must be positive", "maxPayloadKg");
    }
    if (!std::isfinite(fuelCapacityLiters) || fuelCapacityLiters <= 0.0) {
        throw InvalidLogisticsDataException("Fuel capacity must be positive", "fuelCapacityLiters");
    }
    if (!std::isfinite(fuelConsumptionPer100Km) || fuelConsumptionPer100Km <= 0.0) {
        throw InvalidLogisticsDataException("Fuel consumption must be positive", "fuelConsumptionPer100Km");
    }
    if (!std::isfinite(odometerKm) || odometerKm < 0.0) {
        throw InvalidLogisticsDataException("Odometer cannot be negative", "odometerKm");
    }
}

void Vehicle::loadCargo(const Cargo& cargo) {
    if (inMaintenance_) {
        throw MaintenanceRequiredException(vehicleId_, odometerKm_);
    }
    const double projectedLoadKg = currentLoadKg_ + cargo.dimensions().weightKg();
    if (projectedLoadKg > maxPayloadKg_) {
        throw CargoOverloadException(vehicleId_, projectedLoadKg, maxPayloadKg_);
    }
    currentLoadKg_ = projectedLoadKg;
}

double Vehicle::calculateFuelNeeded(double distanceKm) const {
    if (!std::isfinite(distanceKm) || distanceKm < 0.0) {
        throw InvalidLogisticsDataException("Distance cannot be negative", "distanceKm");
    }
    return (distanceKm / 100.0) * fuelConsumptionPer100Km_;
}

double Vehicle::refuel(double liters) {
    if (!std::isfinite(liters) || liters <= 0.0) {
        throw InvalidLogisticsDataException("Refuel liters must be positive", "liters");
    }
    const double remainingTankSpace = std::max(0.0, fuelCapacityLiters_ - currentFuelLiters_);
    const double addedLiters = std::min(liters, remainingTankSpace);
    currentFuelLiters_ += addedLiters;
    return addedLiters;
}

double Vehicle::driveDistance(double distanceKm) {
    if (!std::isfinite(distanceKm) || distanceKm <= 0.0) {
        throw InvalidLogisticsDataException("Drive distance must be positive", "distanceKm");
    }
    if (inMaintenance_ || isMaintenanceDue(kDefaultMaintenanceIntervalKm)) {
        throw MaintenanceRequiredException(vehicleId_, odometerKm_);
    }
    const double fuelNeeded = calculateFuelNeeded(distanceKm);
    if (fuelNeeded > currentFuelLiters_) {
        throw InvalidLogisticsDataException("Insufficient fuel for requested trip distance", "currentFuelLiters");
    }
    currentFuelLiters_ -= fuelNeeded;
    odometerKm_ += distanceKm;
    return fuelNeeded;
}

void Vehicle::unloadAllCargo() {
    currentLoadKg_ = 0.0;
}

bool Vehicle::isMaintenanceDue(double serviceIntervalKm) const {
    if (!std::isfinite(serviceIntervalKm) || serviceIntervalKm <= 0.0) {
        throw InvalidLogisticsDataException("Service interval must be positive", "serviceIntervalKm");
    }
    return (odometerKm_ - lastServiceOdometerKm_) >= serviceIntervalKm;
}

void Vehicle::completeMaintenance() {
    inMaintenance_ = false;
    lastServiceOdometerKm_ = odometerKm_;
}

void Vehicle::sendToMaintenance() {
    inMaintenance_ = true;
}

// ============================================================================
// Truck
// ============================================================================

Truck::Truck(const std::string& vehicleId,
             const std::string& licensePlate,
             double maxPayloadKg,
             double fuelCapacityLiters,
             double fuelConsumptionPer100Km,
             int axleCount,
             bool hasSleeperCab,
             bool hasAdrPermit,
             double odometerKm)
    : Vehicle(vehicleId, licensePlate, maxPayloadKg, fuelCapacityLiters,
              fuelConsumptionPer100Km, odometerKm, false),
      axleCount_(axleCount),
      hasSleeperCab_(hasSleeperCab),
      hasAdrPermit_(hasAdrPermit),
      trailerAttached_(false) {
    if (axleCount < 2) {
        throw InvalidLogisticsDataException("Truck must have at least 2 axles", "axleCount");
    }
}

void Truck::loadCargo(const Cargo& cargo) {
    if (const auto* hazmat = dynamic_cast<const HazardousCargo*>(&cargo)) {
        verifyAdrCargoEligibility(*hazmat);
    }
    Vehicle::loadCargo(cargo);
}

double Truck::calculateFuelNeeded(double distanceKm) const {
    const double baseFuel = Vehicle::calculateFuelNeeded(distanceKm);
    return trailerAttached_ ? baseFuel * kTruckTrailerFuelMultiplier : baseFuel;
}

void Truck::attachTrailer() {
    trailerAttached_ = true;
}

void Truck::detachTrailer() {
    trailerAttached_ = false;
}

void Truck::verifyAdrCargoEligibility(const HazardousCargo& hazmat) const {
    hazmat.validateAdrCompliance();
    if (!hasAdrPermit_) {
        throw HazardousMaterialViolationException(
            hazmat.hazardClass(),
            "Truck " + vehicleId() + " does not have an ADR permit");
    }
}

// ============================================================================
// DeliveryVan
// ============================================================================

DeliveryVan::DeliveryVan(const std::string& vehicleId,
                         const std::string& licensePlate,
                         double maxPayloadKg,
                         double fuelCapacityLiters,
                         double fuelConsumptionPer100Km,
                         double cargoVolumeM3,
                         bool urbanZoneApproved,
                         bool sideSlidingDoor,
                         int maxStopsPerShift)
    : Vehicle(vehicleId, licensePlate, maxPayloadKg, fuelCapacityLiters,
              fuelConsumptionPer100Km, 0.0, false),
      cargoVolumeM3_(cargoVolumeM3),
      urbanZoneApproved_(urbanZoneApproved),
      sideSlidingDoor_(sideSlidingDoor),
      maxStopsPerShift_(maxStopsPerShift) {
    if (!std::isfinite(cargoVolumeM3) || cargoVolumeM3 <= 0.0) {
        throw InvalidLogisticsDataException("Cargo volume must be positive", "cargoVolumeM3");
    }
    if (maxStopsPerShift <= 0) {
        throw InvalidLogisticsDataException("Max stops per shift must be positive", "maxStopsPerShift");
    }
}

void DeliveryVan::loadCargo(const Cargo& cargo) {
    if (const auto* hazmat = dynamic_cast<const HazardousCargo*>(&cargo)) {
        throw HazardousMaterialViolationException(
            hazmat->hazardClass(),
            "Delivery van " + vehicleId() + " cannot transport hazardous cargo");
    }
    const double cargoVolume = cargo.dimensions().calculateVolumeCubicMeters();
    if (cargoVolume > cargoVolumeM3_) {
        throw CargoOverloadException(vehicleId(), cargoVolume, cargoVolumeM3_);
    }
    Vehicle::loadCargo(cargo);
}

double DeliveryVan::calculateFuelNeeded(double distanceKm) const {
    const double baseFuel = Vehicle::calculateFuelNeeded(distanceKm);
    return urbanZoneApproved_ ? baseFuel * kVanUrbanFuelMultiplier : baseFuel;
}

bool DeliveryVan::canEnterCityCenter() const {
    return urbanZoneApproved_ && !inMaintenance();
}

int DeliveryVan::estimateUrbanDeliveries(double shiftHours) const {
    if (!std::isfinite(shiftHours) || shiftHours < 0.0) {
        throw InvalidLogisticsDataException("Shift hours cannot be negative", "shiftHours");
    }
    const double stopsPerHour = sideSlidingDoor_ ? 3.5 : 2.5;
    const double rawEstimate = std::floor(shiftHours * stopsPerHour);
    if (rawEstimate >= static_cast<double>(maxStopsPerShift_)) {
        return maxStopsPerShift_;
    }
    return static_cast<int>(rawEstimate);
}

// ============================================================================
// RefrigeratedTruck
// ============================================================================

RefrigeratedTruck::RefrigeratedTruck(const std::string& vehicleId,
                                     const std::string& licensePlate,
                                     double maxPayloadKg,
                                     double fuelCapacityLiters,
                                     double fuelConsumptionPer100Km,
                                     double currentTempC,
                                     double minSupportedTempC,
                                     double maxSupportedTempC,
                                     bool coolingUnitActive)
    : Vehicle(vehicleId, licensePlate, maxPayloadKg, fuelCapacityLiters,
              fuelConsumptionPer100Km, 0.0, false),
      currentTempC_(currentTempC),
      minSupportedTempC_(minSupportedTempC),
      maxSupportedTempC_(maxSupportedTempC),
      coolingUnitActive_(coolingUnitActive) {
    if (!std::isfinite(minSupportedTempC) || !std::isfinite(maxSupportedTempC) ||
        minSupportedTempC >= maxSupportedTempC) {
        throw InvalidLogisticsDataException(
            "minSupportedTempC must be strictly less than maxSupportedTempC", "minSupportedTempC");
    }
    if (!std::isfinite(currentTempC)) {
        throw InvalidLogisticsDataException("Current temperature must be finite", "currentTempC");
    }
}

void RefrigeratedTruck::loadCargo(const Cargo& cargo) {
    if (const auto* hazmat = dynamic_cast<const HazardousCargo*>(&cargo)) {
        throw HazardousMaterialViolationException(
            hazmat->hazardClass(),
            "Refrigerated truck " + vehicleId() + " cannot transport hazardous cargo");
    }
    if (const auto* perishable = dynamic_cast<const PerishableCargo*>(&cargo)) {
        verifyPerishableSafety(*perishable);
    }
    Vehicle::loadCargo(cargo);
}

double RefrigeratedTruck::calculateFuelNeeded(double distanceKm) const {
    const double baseFuel = Vehicle::calculateFuelNeeded(distanceKm);
    return coolingUnitActive_ ? baseFuel * kReeferCoolingFuelMultiplier : baseFuel;
}

void RefrigeratedTruck::adjustCoolingTemperature(double targetTempC) {
    if (!std::isfinite(targetTempC)) {
        throw InvalidLogisticsDataException("Target temperature must be finite", "targetTempC");
    }
    if (targetTempC < minSupportedTempC_ || targetTempC > maxSupportedTempC_) {
        throw TemperatureViolationException(targetTempC, minSupportedTempC_, maxSupportedTempC_);
    }
    currentTempC_ = targetTempC;
    coolingUnitActive_ = true;
}

void RefrigeratedTruck::verifyPerishableSafety(const PerishableCargo& cargo) const {
    if (!coolingUnitActive_) {
        throw TemperatureViolationException(currentTempC_, cargo.minTempC(), cargo.maxTempC());
    }
    cargo.checkTemperatureCompliance(currentTempC_);
}

// ============================================================================
// Trailer
// ============================================================================

Trailer::Trailer(const std::string& trailerId,
                 const std::string& trailerType,
                 double maxWeightKg,
                 double lengthMeters)
    : trailerId_(trailerId),
      trailerType_(trailerType),
      maxWeightKg_(maxWeightKg),
      currentWeightKg_(0.0),
      lengthMeters_(lengthMeters),
      isCoupled_(false) {
    if (trailerId.empty()) {
        throw InvalidLogisticsDataException("Trailer ID cannot be empty", "trailerId");
    }
    if (trailerType.empty()) {
        throw InvalidLogisticsDataException("Trailer type cannot be empty", "trailerType");
    }
    if (!std::isfinite(maxWeightKg) || maxWeightKg <= 0.0) {
        throw InvalidLogisticsDataException("Max trailer weight must be positive", "maxWeightKg");
    }
    if (!std::isfinite(lengthMeters) || lengthMeters <= 0.0) {
        throw InvalidLogisticsDataException("Trailer length must be positive", "lengthMeters");
    }
}

void Trailer::coupleToTruck(Truck& truck) {
    truck.attachTrailer();
    isCoupled_ = true;
}

void Trailer::decoupleFromTruck(Truck& truck) {
    truck.detachTrailer();
    isCoupled_ = false;
}

void Trailer::loadTrailerWeight(double weightKg) {
    if (!std::isfinite(weightKg) || weightKg <= 0.0) {
        throw InvalidLogisticsDataException("Trailer load weight must be positive", "weightKg");
    }
    const double projectedWeight = currentWeightKg_ + weightKg;
    if (projectedWeight > maxWeightKg_) {
        throw CargoOverloadException(trailerId_, projectedWeight, maxWeightKg_);
    }
    currentWeightKg_ = projectedWeight;
}

double Trailer::remainingCapacityKg() const {
    return std::max(0.0, maxWeightKg_ - currentWeightKg_);
}

// ============================================================================
// Fleet
// ============================================================================

Fleet::Fleet(const std::string& fleetName, const std::string& activeHubCity)
    : fleetName_(fleetName),
      vehicles_(),
      trailers_(),
      activeHubCity_(activeHubCity) {
    if (fleetName.empty()) {
        throw InvalidLogisticsDataException("Fleet name cannot be empty", "fleetName");
    }
    if (activeHubCity.empty()) {
        throw InvalidLogisticsDataException("Active hub city cannot be empty", "activeHubCity");
    }
}

void Fleet::registerVehicle(Vehicle* vehicle) {
    if (vehicle == nullptr) {
        throw InvalidLogisticsDataException("Cannot register null vehicle pointer", "vehicle");
    }
    vehicles_.push_back(vehicle);
}

void Fleet::addTrailer(const Trailer& trailer) {
    trailers_.push_back(trailer);
}

Vehicle* Fleet::findVehicleById(const std::string& vehicleId) const {
    for (Vehicle* vehicle : vehicles_) {
        if (vehicle != nullptr && vehicle->vehicleId() == vehicleId) {
            return vehicle;
        }
    }
    throw VehicleNotFoundException(vehicleId);
}

Vehicle* Fleet::findAvailableVehicleForCargo(const Cargo& cargo) const {
    const double weightKg = cargo.dimensions().weightKg();
    const double volumeM3 = cargo.dimensions().calculateVolumeCubicMeters();
    const auto* perishable = dynamic_cast<const PerishableCargo*>(&cargo);
    const auto* hazmat = dynamic_cast<const HazardousCargo*>(&cargo);

    for (Vehicle* vehicle : vehicles_) {
        if (vehicle == nullptr || vehicle->inMaintenance()) {
            continue;
        }
        const double availablePayload = vehicle->maxPayloadKg() - vehicle->currentLoadKg();
        if (availablePayload < weightKg) {
            continue;
        }

        if (perishable != nullptr) {
            const auto* reefer = dynamic_cast<const RefrigeratedTruck*>(vehicle);
            if (reefer == nullptr) {
                continue;
            }
            if (reefer->minSupportedTempC() > perishable->maxTempC() ||
                reefer->maxSupportedTempC() < perishable->minTempC()) {
                continue;
            }
            return vehicle;
        }

        if (hazmat != nullptr) {
            const auto* truck = dynamic_cast<const Truck*>(vehicle);
            if (truck == nullptr || !truck->hasAdrPermit()) {
                continue;
            }
            return vehicle;
        }

        if (const auto* van = dynamic_cast<const DeliveryVan*>(vehicle)) {
            if (volumeM3 > van->cargoVolumeM3()) {
                continue;
            }
        }

        return vehicle;
    }

    throw VehicleNotFoundException("No suitable vehicle for cargo " + cargo.cargoId());
}

double Fleet::calculateTotalFleetCapacityKg() const {
    double totalCapacityKg = 0.0;
    for (const Vehicle* vehicle : vehicles_) {
        if (vehicle != nullptr) {
            totalCapacityKg += vehicle->maxPayloadKg();
        }
    }
    for (const Trailer& trailer : trailers_) {
        totalCapacityKg += trailer.maxWeightKg();
    }
    return totalCapacityKg;
}

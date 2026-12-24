/**
 * @file Warehousing.cpp
 * @brief Реализация складов, зон хранения, стеллажей, погрузочных рамп и инвентаризации.
 */

#include "Warehousing.h"

#include <utility>

// ============================================================================
// StorageRack
// ============================================================================

StorageRack::StorageRack(const std::string& rackCode,
                         double maxWeightKg,
                         int shelfLevels)
    : rackCode_(rackCode),
      maxWeightKg_(maxWeightKg),
      currentWeightKg_(0.0),
      shelfLevels_(shelfLevels),
      occupiedShelves_(0) {
    if (rackCode_.empty()) {
        throw InvalidLogisticsDataException("Rack code must not be empty", "rackCode");
    }
    if (maxWeightKg_ <= 0.0) {
        throw InvalidLogisticsDataException("Rack max weight must be positive", "maxWeightKg");
    }
    if (shelfLevels_ <= 0) {
        throw InvalidLogisticsDataException("Rack shelf levels must be positive", "shelfLevels");
    }
}

void StorageRack::placeCargo(const Cargo& cargo) {
    if (occupiedShelves_ >= shelfLevels_) {
        throw WarehouseCapacityException(rackCode_, shelfLevels_);
    }
    const double cargoWeight = cargo.dimensions().weightKg();
    if (currentWeightKg_ + cargoWeight > maxWeightKg_) {
        throw CargoOverloadException(rackCode_, currentWeightKg_ + cargoWeight, maxWeightKg_);
    }
    currentWeightKg_ += cargoWeight;
    ++occupiedShelves_;
}

void StorageRack::removeCargoWeight(double weightKg) {
    if (weightKg <= 0.0 || weightKg > currentWeightKg_) {
        throw InvalidLogisticsDataException(
            "Weight to remove must be in (0, currentWeightKg]", "weightKg");
    }
    currentWeightKg_ -= weightKg;
    if (currentWeightKg_ < 0.0) {
        currentWeightKg_ = 0.0;
    }
    if (occupiedShelves_ > 0) {
        --occupiedShelves_;
    }
}

double StorageRack::utilizationPercent() const {
    return (currentWeightKg_ / maxWeightKg_) * 100.0;
}

// ============================================================================
// StorageZone
// ============================================================================

StorageZone::StorageZone(const std::string& zoneCode,
                         const std::string& zoneType,
                         double targetTempC,
                         int maxRacks,
                         bool hazmatCertified)
    : zoneCode_(zoneCode),
      zoneType_(zoneType),
      targetTempC_(targetTempC),
      maxRacks_(maxRacks),
      racks_(),
      hazmatCertified_(hazmatCertified) {
    if (zoneCode_.empty()) {
        throw InvalidLogisticsDataException("Zone code must not be empty", "zoneCode");
    }
    if (zoneType_.empty()) {
        throw InvalidLogisticsDataException("Zone type must not be empty", "zoneType");
    }
    if (targetTempC_ < -100.0 || targetTempC_ > 100.0) {
        throw InvalidLogisticsDataException(
            "Target temperature must be in [-100, 100] C", "targetTempC");
    }
    if (maxRacks_ <= 0) {
        throw InvalidLogisticsDataException("Max racks must be positive", "maxRacks");
    }
}

void StorageZone::addRack(const StorageRack& rack) {
    if (static_cast<int>(racks_.size()) >= maxRacks_) {
        throw WarehouseCapacityException(zoneCode_, maxRacks_);
    }
    racks_.push_back(rack);
}

void StorageZone::storeCargoInZone(const Cargo& cargo) {
    if (const auto* hazmat = dynamic_cast<const HazardousCargo*>(&cargo)) {
        if (!hazmatCertified_) {
            throw HazardousMaterialViolationException(
                hazmat->hazardClass(), "Zone not hazmat certified");
        }
    }
    if (const auto* perishable = dynamic_cast<const PerishableCargo*>(&cargo)) {
        validateZoneClimate(*perishable);
    }

    const double cargoWeight = cargo.dimensions().weightKg();
    for (auto& rack : racks_) {
        if (rack.occupiedShelves() < rack.shelfLevels() &&
            rack.currentWeightKg() + cargoWeight <= rack.maxWeightKg()) {
            rack.placeCargo(cargo);
            return;
        }
    }

    throw WarehouseCapacityException(zoneCode_, maxRacks_);
}

void StorageZone::validateZoneClimate(const PerishableCargo& cargo) const {
    cargo.checkTemperatureCompliance(targetTempC_);
}

double StorageZone::calculateZoneLoadKg() const {
    double totalKg = 0.0;
    for (const auto& rack : racks_) {
        totalKg += rack.currentWeightKg();
    }
    return totalKg;
}

// ============================================================================
// LoadingDock
// ============================================================================

LoadingDock::LoadingDock(int dockNumber,
                         double maxVehicleLengthM,
                         double throughputTonsPerHour)
    : dockNumber_(dockNumber),
      maxVehicleLengthM_(maxVehicleLengthM),
      isOccupied_(false),
      currentVehicleId_(),
      throughputTonsPerHour_(throughputTonsPerHour) {
    if (dockNumber_ <= 0) {
        throw InvalidLogisticsDataException("Dock number must be positive", "dockNumber");
    }
    if (maxVehicleLengthM_ <= 0.0) {
        throw InvalidLogisticsDataException(
            "Max vehicle length must be positive", "maxVehicleLengthM");
    }
    if (throughputTonsPerHour_ <= 0.0) {
        throw InvalidLogisticsDataException(
            "Dock throughput must be positive", "throughputTonsPerHour");
    }
}

void LoadingDock::assignVehicle(const Vehicle& vehicle) {
    if (isOccupied_) {
        throw WarehouseCapacityException("DOCK-" + std::to_string(dockNumber_), 1);
    }
    if (vehicle.inMaintenance()) {
        throw MaintenanceRequiredException(vehicle.vehicleId(), vehicle.odometerKm());
    }
    isOccupied_ = true;
    currentVehicleId_ = vehicle.vehicleId();
}

void LoadingDock::releaseDock() {
    isOccupied_ = false;
    currentVehicleId_.clear();
}

double LoadingDock::estimateLoadingHours(double cargoWeightKg) const {
    if (cargoWeightKg < 0.0) {
        throw InvalidLogisticsDataException(
            "Cargo weight cannot be negative", "cargoWeightKg");
    }
    const double cargoTons = cargoWeightKg / 1000.0;
    return cargoTons / throughputTonsPerHour_;
}

// ============================================================================
// InventoryRecord
// ============================================================================

InventoryRecord::InventoryRecord(const std::string& recordId,
                                 const std::string& cargoId,
                                 const std::string& warehouseCode,
                                 const std::string& zoneCode,
                                 double storedHours,
                                 bool inspected)
    : recordId_(recordId),
      cargoId_(cargoId),
      warehouseCode_(warehouseCode),
      zoneCode_(zoneCode),
      storedHours_(storedHours),
      inspected_(inspected) {
    if (recordId_.empty()) {
        throw InvalidLogisticsDataException("Record ID must not be empty", "recordId");
    }
    if (cargoId_.empty()) {
        throw InvalidLogisticsDataException("Cargo ID must not be empty", "cargoId");
    }
    if (warehouseCode_.empty()) {
        throw InvalidLogisticsDataException(
            "Warehouse code must not be empty", "warehouseCode");
    }
    if (zoneCode_.empty()) {
        throw InvalidLogisticsDataException("Zone code must not be empty", "zoneCode");
    }
    if (storedHours_ < 0.0) {
        throw InvalidLogisticsDataException(
            "Stored hours cannot be negative", "storedHours");
    }
}

void InventoryRecord::incrementStorageTime(double additionalHours) {
    if (additionalHours <= 0.0) {
        throw InvalidLogisticsDataException(
            "Additional storage hours must be positive", "additionalHours");
    }
    storedHours_ += additionalHours;
}

void InventoryRecord::markInspected() {
    inspected_ = true;
}

double InventoryRecord::calculateStorageFee(double hourlyRate) const {
    if (hourlyRate < 0.0) {
        throw InvalidLogisticsDataException(
            "Hourly storage rate cannot be negative", "hourlyRate");
    }
    return storedHours_ * hourlyRate;
}

// ============================================================================
// Warehouse
// ============================================================================

Warehouse::Warehouse(const std::string& warehouseCode,
                     const std::string& name,
                     const Address& address,
                     double maxTotalCapacityKg)
    : warehouseCode_(warehouseCode),
      name_(name),
      address_(address),
      zones_(),
      docks_(),
      records_(),
      maxTotalCapacityKg_(maxTotalCapacityKg) {
    if (warehouseCode_.empty()) {
        throw InvalidLogisticsDataException(
            "Warehouse code must not be empty", "warehouseCode");
    }
    if (name_.empty()) {
        throw InvalidLogisticsDataException("Warehouse name must not be empty", "name");
    }
    if (maxTotalCapacityKg_ <= 0.0) {
        throw InvalidLogisticsDataException(
            "Max total capacity must be positive", "maxTotalCapacityKg");
    }
}

void Warehouse::addStorageZone(const StorageZone& zone) {
    for (const auto& existing : zones_) {
        if (existing.zoneCode() == zone.zoneCode()) {
            throw InvalidLogisticsDataException(
                "Storage zone already exists: " + zone.zoneCode(), "zoneCode");
        }
    }
    zones_.push_back(zone);
}

void Warehouse::addLoadingDock(const LoadingDock& dock) {
    docks_.push_back(dock);
}

InventoryRecord Warehouse::receiveCargo(const Cargo& cargo, const std::string& zoneCode) {
    const double cargoWeight = cargo.dimensions().weightKg();
    if (calculateCurrentInventoryKg() + cargoWeight > maxTotalCapacityKg_) {
        throw WarehouseCapacityException(
            warehouseCode_, static_cast<int>(maxTotalCapacityKg_));
    }

    for (auto& zone : zones_) {
        if (zone.zoneCode() == zoneCode) {
            zone.storeCargoInZone(cargo);
            InventoryRecord record(
                "REC-" + std::to_string(records_.size() + 1),
                cargo.cargoId(),
                warehouseCode_,
                zoneCode);
            records_.push_back(record);
            return record;
        }
    }

    throw InvalidLogisticsDataException("Storage zone not found: " + zoneCode, "zoneCode");
}

void Warehouse::dispatchCargo(const std::string& cargoId,
                              const Cargo& cargo,
                              Vehicle& vehicle) {
    auto recordIt = records_.end();
    for (auto it = records_.begin(); it != records_.end(); ++it) {
        if (it->cargoId() == cargoId) {
            recordIt = it;
            break;
        }
    }
    if (recordIt == records_.end()) {
        throw InvalidLogisticsDataException(
            "Cargo not found in warehouse inventory: " + cargoId, "cargoId");
    }

    vehicle.loadCargo(cargo);

    const std::string targetZoneCode = recordIt->zoneCode();
    records_.erase(recordIt);

    const double cargoWeight = cargo.dimensions().weightKg();
    for (auto& zone : zones_) {
        if (zone.zoneCode() == targetZoneCode) {
            std::vector<StorageRack> updatedRacks = zone.racks();
            bool removed = false;

            for (auto& rack : updatedRacks) {
                if (rack.occupiedShelves() > 0 && rack.currentWeightKg() >= cargoWeight) {
                    rack.removeCargoWeight(cargoWeight);
                    removed = true;
                    break;
                }
            }
            if (!removed) {
                for (auto& rack : updatedRacks) {
                    if (rack.currentWeightKg() >= cargoWeight) {
                        rack.removeCargoWeight(cargoWeight);
                        removed = true;
                        break;
                    }
                }
            }

            if (removed) {
                StorageZone rebuilt(zone.zoneCode(),
                                    zone.zoneType(),
                                    zone.targetTempC(),
                                    zone.maxRacks(),
                                    zone.hazmatCertified());
                for (const auto& rack : updatedRacks) {
                    rebuilt.addRack(rack);
                }
                zone = std::move(rebuilt);
            }
            break;
        }
    }
}

double Warehouse::calculateCurrentInventoryKg() const {
    double totalKg = 0.0;
    for (const auto& zone : zones_) {
        totalKg += zone.calculateZoneLoadKg();
    }
    return totalKg;
}

int Warehouse::auditAllRecords() {
    int auditedCount = 0;
    for (auto& record : records_) {
        if (!record.isInspected()) {
            record.markInspected();
            ++auditedCount;
        }
    }
    return auditedCount;
}

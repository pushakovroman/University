/**
 * @file Warehousing.h
 * @brief Склады, зоны хранения, стеллажи, погрузочные рампы и инвентаризация.
 * @details Содержит 5 доменных классов: StorageRack, StorageZone, LoadingDock, InventoryRecord, Warehouse.
 */

#ifndef LOGISTICS_WAREHOUSING_H
#define LOGISTICS_WAREHOUSING_H

#include "CargoAndCustoms.h"
#include "FleetAndVehicles.h"
#include "GeoAndRouting.h"
#include "LogisticsExceptions.h"
#include <string>
#include <vector>

class StorageRack {
public:
    StorageRack(const std::string& rackCode,
                double maxWeightKg = 2000.0,
                int shelfLevels = 4);

    void placeCargo(const Cargo& cargo);
    void removeCargoWeight(double weightKg);
    double utilizationPercent() const;

    const std::string& rackCode() const noexcept { return rackCode_; }
    double maxWeightKg() const noexcept { return maxWeightKg_; }
    double currentWeightKg() const noexcept { return currentWeightKg_; }
    int shelfLevels() const noexcept { return shelfLevels_; }
    int occupiedShelves() const noexcept { return occupiedShelves_; }

private:
    std::string rackCode_;
    double maxWeightKg_;
    double currentWeightKg_;
    int shelfLevels_;
    int occupiedShelves_;
};

class StorageZone {
public:
    StorageZone(const std::string& zoneCode,
                const std::string& zoneType = "General",
                double targetTempC = 18.0,
                int maxRacks = 10,
                bool hazmatCertified = false);

    void addRack(const StorageRack& rack);
    void storeCargoInZone(const Cargo& cargo);
    void validateZoneClimate(const PerishableCargo& cargo) const;
    double calculateZoneLoadKg() const;

    const std::string& zoneCode() const noexcept { return zoneCode_; }
    const std::string& zoneType() const noexcept { return zoneType_; }
    double targetTempC() const noexcept { return targetTempC_; }
    int maxRacks() const noexcept { return maxRacks_; }
    const std::vector<StorageRack>& racks() const noexcept { return racks_; }
    bool hazmatCertified() const noexcept { return hazmatCertified_; }

private:
    std::string zoneCode_;
    std::string zoneType_;
    double targetTempC_;
    int maxRacks_;
    std::vector<StorageRack> racks_;
    bool hazmatCertified_;
};

class LoadingDock {
public:
    LoadingDock(int dockNumber,
                double maxVehicleLengthM = 18.0,
                double throughputTonsPerHour = 12.0);

    void assignVehicle(const Vehicle& vehicle);
    void releaseDock();
    double estimateLoadingHours(double cargoWeightKg) const;

    int dockNumber() const noexcept { return dockNumber_; }
    double maxVehicleLengthM() const noexcept { return maxVehicleLengthM_; }
    bool isOccupied() const noexcept { return isOccupied_; }
    const std::string& currentVehicleId() const noexcept { return currentVehicleId_; }
    double throughputTonsPerHour() const noexcept { return throughputTonsPerHour_; }

private:
    int dockNumber_;
    double maxVehicleLengthM_;
    bool isOccupied_;
    std::string currentVehicleId_;
    double throughputTonsPerHour_;
};

class InventoryRecord {
public:
    InventoryRecord(const std::string& recordId,
                    const std::string& cargoId,
                    const std::string& warehouseCode,
                    const std::string& zoneCode,
                    double storedHours = 0.0,
                    bool inspected = false);

    void incrementStorageTime(double additionalHours);
    void markInspected();
    double calculateStorageFee(double hourlyRate) const;

    const std::string& recordId() const noexcept { return recordId_; }
    const std::string& cargoId() const noexcept { return cargoId_; }
    const std::string& warehouseCode() const noexcept { return warehouseCode_; }
    const std::string& zoneCode() const noexcept { return zoneCode_; }
    double storedHours() const noexcept { return storedHours_; }
    bool isInspected() const noexcept { return inspected_; }

private:
    std::string recordId_;
    std::string cargoId_;
    std::string warehouseCode_;
    std::string zoneCode_;
    double storedHours_;
    bool inspected_;
};

class Warehouse {
public:
    Warehouse(const std::string& warehouseCode,
              const std::string& name,
              const Address& address,
              double maxTotalCapacityKg = 50000.0);

    void addStorageZone(const StorageZone& zone);
    void addLoadingDock(const LoadingDock& dock);
    InventoryRecord receiveCargo(const Cargo& cargo, const std::string& zoneCode);
    void dispatchCargo(const std::string& cargoId, const Cargo& cargo, Vehicle& vehicle);
    double calculateCurrentInventoryKg() const;
    int auditAllRecords();

    const std::string& warehouseCode() const noexcept { return warehouseCode_; }
    const std::string& name() const noexcept { return name_; }
    const Address& address() const noexcept { return address_; }
    const std::vector<StorageZone>& zones() const noexcept { return zones_; }
    const std::vector<LoadingDock>& docks() const noexcept { return docks_; }
    const std::vector<InventoryRecord>& records() const noexcept { return records_; }
    double maxTotalCapacityKg() const noexcept { return maxTotalCapacityKg_; }

private:
    std::string warehouseCode_;
    std::string name_;
    Address address_;
    std::vector<StorageZone> zones_;
    std::vector<LoadingDock> docks_;
    std::vector<InventoryRecord> records_;
    double maxTotalCapacityKg_;
};

#endif // LOGISTICS_WAREHOUSING_H

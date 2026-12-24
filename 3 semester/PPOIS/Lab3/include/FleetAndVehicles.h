/**
 * @file FleetAndVehicles.h
 * @brief Автопарк, грузовики, фургоны, рефрижераторы и прицепы.
 * @details Содержит 6 доменных классов: Vehicle, Truck, DeliveryVan, RefrigeratedTruck, Trailer, Fleet.
 */

#ifndef LOGISTICS_FLEET_AND_VEHICLES_H
#define LOGISTICS_FLEET_AND_VEHICLES_H

#include "CargoAndCustoms.h"
#include "GeoAndRouting.h"
#include "LogisticsExceptions.h"
#include <string>
#include <vector>

class Vehicle {
public:
    Vehicle(const std::string& vehicleId,
            const std::string& licensePlate,
            double maxPayloadKg,
            double fuelCapacityLiters,
            double fuelConsumptionPer100Km,
            double odometerKm = 0.0,
            bool inMaintenance = false);
    virtual ~Vehicle() = default;

    virtual void loadCargo(const Cargo& cargo);
    virtual double calculateFuelNeeded(double distanceKm) const;
    double refuel(double liters);
    double driveDistance(double distanceKm);
    void unloadAllCargo();
    bool isMaintenanceDue(double serviceIntervalKm = 15000.0) const;
    void completeMaintenance();
    void sendToMaintenance();

    const std::string& vehicleId() const noexcept { return vehicleId_; }
    const std::string& licensePlate() const noexcept { return licensePlate_; }
    double maxPayloadKg() const noexcept { return maxPayloadKg_; }
    double currentLoadKg() const noexcept { return currentLoadKg_; }
    double fuelCapacityLiters() const noexcept { return fuelCapacityLiters_; }
    double currentFuelLiters() const noexcept { return currentFuelLiters_; }
    double fuelConsumptionPer100Km() const noexcept { return fuelConsumptionPer100Km_; }
    double odometerKm() const noexcept { return odometerKm_; }
    double lastServiceOdometerKm() const noexcept { return lastServiceOdometerKm_; }
    bool inMaintenance() const noexcept { return inMaintenance_; }

private:
    std::string vehicleId_;
    std::string licensePlate_;
    double maxPayloadKg_;
    double currentLoadKg_;
    double fuelCapacityLiters_;
    double currentFuelLiters_;
    double fuelConsumptionPer100Km_;
    double odometerKm_;
    double lastServiceOdometerKm_;
    bool inMaintenance_;
};

class Truck : public Vehicle {
public:
    Truck(const std::string& vehicleId,
          const std::string& licensePlate,
          double maxPayloadKg,
          double fuelCapacityLiters,
          double fuelConsumptionPer100Km,
          int axleCount = 3,
          bool hasSleeperCab = true,
          bool hasAdrPermit = false,
          double odometerKm = 0.0);

    void loadCargo(const Cargo& cargo) override;
    double calculateFuelNeeded(double distanceKm) const override;
    void attachTrailer();
    void detachTrailer();
    void verifyAdrCargoEligibility(const HazardousCargo& hazmat) const;

    int axleCount() const noexcept { return axleCount_; }
    bool hasSleeperCab() const noexcept { return hasSleeperCab_; }
    bool hasAdrPermit() const noexcept { return hasAdrPermit_; }
    bool trailerAttached() const noexcept { return trailerAttached_; }

private:
    int axleCount_;
    bool hasSleeperCab_;
    bool hasAdrPermit_;
    bool trailerAttached_;
};

class DeliveryVan : public Vehicle {
public:
    DeliveryVan(const std::string& vehicleId,
                const std::string& licensePlate,
                double maxPayloadKg,
                double fuelCapacityLiters,
                double fuelConsumptionPer100Km,
                double cargoVolumeM3 = 14.0,
                bool urbanZoneApproved = true,
                bool sideSlidingDoor = true,
                int maxStopsPerShift = 25);

    void loadCargo(const Cargo& cargo) override;
    double calculateFuelNeeded(double distanceKm) const override;
    bool canEnterCityCenter() const;
    int estimateUrbanDeliveries(double shiftHours) const;

    double cargoVolumeM3() const noexcept { return cargoVolumeM3_; }
    bool urbanZoneApproved() const noexcept { return urbanZoneApproved_; }
    bool sideSlidingDoor() const noexcept { return sideSlidingDoor_; }
    int maxStopsPerShift() const noexcept { return maxStopsPerShift_; }

private:
    double cargoVolumeM3_;
    bool urbanZoneApproved_;
    bool sideSlidingDoor_;
    int maxStopsPerShift_;
};

class RefrigeratedTruck : public Vehicle {
public:
    RefrigeratedTruck(const std::string& vehicleId,
                      const std::string& licensePlate,
                      double maxPayloadKg,
                      double fuelCapacityLiters,
                      double fuelConsumptionPer100Km,
                      double currentTempC = 2.0,
                      double minSupportedTempC = -20.0,
                      double maxSupportedTempC = 12.0,
                      bool coolingUnitActive = true);

    void loadCargo(const Cargo& cargo) override;
    double calculateFuelNeeded(double distanceKm) const override;
    void adjustCoolingTemperature(double targetTempC);
    void verifyPerishableSafety(const PerishableCargo& cargo) const;

    double currentTempC() const noexcept { return currentTempC_; }
    double minSupportedTempC() const noexcept { return minSupportedTempC_; }
    double maxSupportedTempC() const noexcept { return maxSupportedTempC_; }
    bool coolingUnitActive() const noexcept { return coolingUnitActive_; }

private:
    double currentTempC_;
    double minSupportedTempC_;
    double maxSupportedTempC_;
    bool coolingUnitActive_;
};

class Trailer {
public:
    Trailer(const std::string& trailerId,
            const std::string& trailerType,
            double maxWeightKg,
            double lengthMeters = 13.6);

    void coupleToTruck(Truck& truck);
    void decoupleFromTruck(Truck& truck);
    void loadTrailerWeight(double weightKg);
    double remainingCapacityKg() const;

    const std::string& trailerId() const noexcept { return trailerId_; }
    const std::string& trailerType() const noexcept { return trailerType_; }
    double maxWeightKg() const noexcept { return maxWeightKg_; }
    double currentWeightKg() const noexcept { return currentWeightKg_; }
    double lengthMeters() const noexcept { return lengthMeters_; }
    bool isCoupled() const noexcept { return isCoupled_; }

private:
    std::string trailerId_;
    std::string trailerType_;
    double maxWeightKg_;
    double currentWeightKg_;
    double lengthMeters_;
    bool isCoupled_;
};

class Fleet {
public:
    explicit Fleet(const std::string& fleetName = "Main Fleet",
                   const std::string& activeHubCity = "Minsk");

    void registerVehicle(Vehicle* vehicle);
    void addTrailer(const Trailer& trailer);
    Vehicle* findVehicleById(const std::string& vehicleId) const;
    Vehicle* findAvailableVehicleForCargo(const Cargo& cargo) const;
    double calculateTotalFleetCapacityKg() const;

    const std::string& fleetName() const noexcept { return fleetName_; }
    const std::vector<Vehicle*>& vehicles() const noexcept { return vehicles_; }
    const std::vector<Trailer>& trailers() const noexcept { return trailers_; }
    const std::string& activeHubCity() const noexcept { return activeHubCity_; }

private:
    std::string fleetName_;
    std::vector<Vehicle*> vehicles_;
    std::vector<Trailer> trailers_;
    std::string activeHubCity_;
};

#endif // LOGISTICS_FLEET_AND_VEHICLES_H

/**
 * @file StaffAndMaintenance.h
 * @brief Персонал (водители, диспетчеры, логисты, механики), права, запчасти и ТО.
 * @details Содержит 8 доменных классов: DriverLicense, Employee, Driver, Dispatcher,
 * Logistician, Mechanic, SparePart, MaintenanceRecord.
 */

#ifndef LOGISTICS_STAFF_AND_MAINTENANCE_H
#define LOGISTICS_STAFF_AND_MAINTENANCE_H

#include "CargoAndCustoms.h"
#include "FleetAndVehicles.h"
#include "GeoAndRouting.h"
#include "LogisticsExceptions.h"
#include <string>

class DriverLicense {
public:
    DriverLicense(const std::string& licenseNumber = "BY-CE-10001",
                  const std::string& category = "CE",
                  int issueYear = 2020,
                  int expiryYear = 2030,
                  bool adrEndorsed = false,
                  int penaltyPoints = 0);

    bool isValidInYear(int currentYear) const;
    void validateForYear(const std::string& driverId, int currentYear) const;
    bool canOperateHeavyTruck() const;
    void addPenaltyPoints(int points);

    const std::string& licenseNumber() const noexcept { return licenseNumber_; }
    const std::string& category() const noexcept { return category_; }
    int issueYear() const noexcept { return issueYear_; }
    int expiryYear() const noexcept { return expiryYear_; }
    bool adrEndorsed() const noexcept { return adrEndorsed_; }
    int penaltyPoints() const noexcept { return penaltyPoints_; }

private:
    std::string licenseNumber_;
    std::string category_;
    int issueYear_;
    int expiryYear_;
    bool adrEndorsed_;
    int penaltyPoints_;
};

class Employee {
public:
    Employee(const std::string& employeeId,
             const std::string& fullName,
             const std::string& role,
             double baseSalary,
             int yearsOfExperience = 1,
             bool onDuty = false);
    virtual ~Employee() = default;

    void startShift();
    void endShift();
    virtual double calculateMonthlySalary() const;
    double calculateExperienceBonus() const;

    const std::string& employeeId() const noexcept { return employeeId_; }
    const std::string& fullName() const noexcept { return fullName_; }
    const std::string& role() const noexcept { return role_; }
    double baseSalary() const noexcept { return baseSalary_; }
    int yearsOfExperience() const noexcept { return yearsOfExperience_; }
    bool isOnDuty() const noexcept { return onDuty_; }

private:
    std::string employeeId_;
    std::string fullName_;
    std::string role_;
    double baseSalary_;
    int yearsOfExperience_;
    bool onDuty_;
};

class Driver : public Employee {
public:
    Driver(const std::string& employeeId,
           const std::string& fullName,
           double baseSalary,
           int yearsOfExperience,
           const DriverLicense& license,
           double maxDailyHours = 9.0,
           double safetyRating = 4.8);

    double calculateMonthlySalary() const override;
    void assignVehicle(const Vehicle& vehicle, int currentYear);
    void logDrivingHours(double hours);
    void restResetHours();
    void updateSafetyRating(double tripScore);

    const DriverLicense& license() const noexcept { return license_; }
    double drivenHoursToday() const noexcept { return drivenHoursToday_; }
    double maxDailyHours() const noexcept { return maxDailyHours_; }
    double safetyRating() const noexcept { return safetyRating_; }
    const std::string& assignedVehicleId() const noexcept { return assignedVehicleId_; }

private:
    DriverLicense license_;
    double drivenHoursToday_;
    double maxDailyHours_;
    double safetyRating_;
    std::string assignedVehicleId_;
};

class Dispatcher : public Employee {
public:
    Dispatcher(const std::string& employeeId,
               const std::string& fullName,
               double baseSalary,
               int yearsOfExperience,
               const std::string& shiftZone = "Central-EU");

    double calculateMonthlySalary() const override;
    void assignRouteToDriver(Driver& driver,
                             const Route& route,
                             const Vehicle& vehicle,
                             int currentYear);
    void handleTrafficAlert(TrafficMonitor& monitor, double severityMultiplier, double currentHour);

    const std::string& shiftZone() const noexcept { return shiftZone_; }
    int managedRoutesCount() const noexcept { return managedRoutesCount_; }
    int activeAlertsCount() const noexcept { return activeAlertsCount_; }

private:
    std::string shiftZone_;
    int managedRoutesCount_;
    int activeAlertsCount_;
};

class Logistician : public Employee {
public:
    Logistician(const std::string& employeeId,
                const std::string& fullName,
                double baseSalary,
                int yearsOfExperience,
                const std::string& certificationCode = "CILT-L3");

    double calculateMonthlySalary() const override;
    double optimizeCargoConsolidation(const Cargo& cargo, const Vehicle& vehicle);
    double evaluateRouteCostEfficiency(const Route& route,
                                       const Vehicle& vehicle,
                                       double fuelPricePerLiter) const;

    const std::string& certificationCode() const noexcept { return certificationCode_; }
    int plannedShipmentsCount() const noexcept { return plannedShipmentsCount_; }
    double costSavingsPercent() const noexcept { return costSavingsPercent_; }

private:
    std::string certificationCode_;
    int plannedShipmentsCount_;
    double costSavingsPercent_;
};

class Mechanic : public Employee {
public:
    Mechanic(const std::string& employeeId,
             const std::string& fullName,
             double baseSalary,
             int yearsOfExperience,
             const std::string& specialization = "Heavy Diesel",
             int certificationGrade = 4);

    double calculateMonthlySalary() const override;
    bool inspectVehicle(const Vehicle& vehicle, double serviceIntervalKm = 15000.0) const;
    double performRepair(Vehicle& vehicle, double laborHours);

    const std::string& specialization() const noexcept { return specialization_; }
    int certificationGrade() const noexcept { return certificationGrade_; }
    int completedRepairsCount() const noexcept { return completedRepairsCount_; }

private:
    std::string specialization_;
    int certificationGrade_;
    int completedRepairsCount_;
};

class SparePart {
public:
    SparePart(const std::string& partNumber,
              const std::string& partName,
              double unitCost,
              int stockQuantity,
              const std::string& compatibleCategory = "HeavyTruck");

    double consumeStock(int quantity);
    void restock(int quantity);
    double calculateTotalStockValue() const;

    const std::string& partNumber() const noexcept { return partNumber_; }
    const std::string& partName() const noexcept { return partName_; }
    double unitCost() const noexcept { return unitCost_; }
    int stockQuantity() const noexcept { return stockQuantity_; }
    const std::string& compatibleCategory() const noexcept { return compatibleCategory_; }

private:
    std::string partNumber_;
    std::string partName_;
    double unitCost_;
    int stockQuantity_;
    std::string compatibleCategory_;
};

class MaintenanceRecord {
public:
    MaintenanceRecord(const std::string& recordId,
                      const std::string& vehicleId,
                      const std::string& serviceType,
                      double odometerAtServiceKm);

    void addSparePartUsage(SparePart& part, int quantity);
    double executeService(Mechanic& mechanic, Vehicle& vehicle, double laborHours);
    double totalServiceCost() const;

    const std::string& recordId() const noexcept { return recordId_; }
    const std::string& vehicleId() const noexcept { return vehicleId_; }
    const std::string& serviceType() const noexcept { return serviceType_; }
    double odometerAtServiceKm() const noexcept { return odometerAtServiceKm_; }
    double laborCost() const noexcept { return laborCost_; }
    double partsCost() const noexcept { return partsCost_; }
    bool isCompleted() const noexcept { return completed_; }

private:
    std::string recordId_;
    std::string vehicleId_;
    std::string serviceType_;
    double odometerAtServiceKm_;
    double laborCost_;
    double partsCost_;
    bool completed_;
};

#endif // LOGISTICS_STAFF_AND_MAINTENANCE_H

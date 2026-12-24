/**
 * @file StaffAndMaintenance.cpp
 * @brief Реализация персонала, водительских прав, запчастей и технического обслуживания.
 */

#include "StaffAndMaintenance.h"

#include <algorithm>

// ============================================================================
// DriverLicense
// ============================================================================

DriverLicense::DriverLicense(const std::string& licenseNumber,
                             const std::string& category,
                             int issueYear,
                             int expiryYear,
                             bool adrEndorsed,
                             int penaltyPoints)
    : licenseNumber_(licenseNumber),
      category_(category),
      issueYear_(issueYear),
      expiryYear_(expiryYear),
      adrEndorsed_(adrEndorsed),
      penaltyPoints_(penaltyPoints) {
    if (licenseNumber_.empty()) {
        throw InvalidLogisticsDataException(
            "License number must not be empty", "licenseNumber");
    }
    if (category_.empty()) {
        throw InvalidLogisticsDataException("License category must not be empty", "category");
    }
    if (issueYear_ <= 0) {
        throw InvalidLogisticsDataException("Issue year must be positive", "issueYear");
    }
    if (expiryYear_ < issueYear_) {
        throw InvalidLogisticsDataException(
            "Expiry year cannot be earlier than issue year", "expiryYear");
    }
    if (penaltyPoints_ < 0) {
        throw InvalidLogisticsDataException(
            "Penalty points cannot be negative", "penaltyPoints");
    }
}

bool DriverLicense::isValidInYear(int currentYear) const {
    return currentYear >= issueYear_ && currentYear <= expiryYear_ && penaltyPoints_ < 12;
}

void DriverLicense::validateForYear(const std::string& driverId, int currentYear) const {
    if (!isValidInYear(currentYear)) {
        throw DriverLicenseExpiredException(driverId, licenseNumber_);
    }
}

bool DriverLicense::canOperateHeavyTruck() const {
    return category_ == "C" || category_ == "CE" || category_ == "C1E";
}

void DriverLicense::addPenaltyPoints(int points) {
    if (points <= 0) {
        throw InvalidLogisticsDataException("Penalty points to add must be positive", "points");
    }
    penaltyPoints_ += points;
}

// ============================================================================
// Employee
// ============================================================================

Employee::Employee(const std::string& employeeId,
                   const std::string& fullName,
                   const std::string& role,
                   double baseSalary,
                   int yearsOfExperience,
                   bool onDuty)
    : employeeId_(employeeId),
      fullName_(fullName),
      role_(role),
      baseSalary_(baseSalary),
      yearsOfExperience_(yearsOfExperience),
      onDuty_(onDuty) {
    if (employeeId_.empty()) {
        throw InvalidLogisticsDataException("Employee ID must not be empty", "employeeId");
    }
    if (fullName_.empty()) {
        throw InvalidLogisticsDataException("Full name must not be empty", "fullName");
    }
    if (role_.empty()) {
        throw InvalidLogisticsDataException("Employee role must not be empty", "role");
    }
    if (baseSalary_ <= 0.0) {
        throw InvalidLogisticsDataException("Base salary must be positive", "baseSalary");
    }
    if (yearsOfExperience_ < 0) {
        throw InvalidLogisticsDataException(
            "Years of experience cannot be negative", "yearsOfExperience");
    }
}

void Employee::startShift() {
    onDuty_ = true;
}

void Employee::endShift() {
    onDuty_ = false;
}

double Employee::calculateMonthlySalary() const {
    return baseSalary_ + calculateExperienceBonus();
}

double Employee::calculateExperienceBonus() const {
    const double bonusRate = std::min(0.30, static_cast<double>(yearsOfExperience_) * 0.02);
    return baseSalary_ * bonusRate;
}

// ============================================================================
// Driver
// ============================================================================

Driver::Driver(const std::string& employeeId,
               const std::string& fullName,
               double baseSalary,
               int yearsOfExperience,
               const DriverLicense& license,
               double maxDailyHours,
               double safetyRating)
    : Employee(employeeId, fullName, "Driver", baseSalary, yearsOfExperience, false),
      license_(license),
      drivenHoursToday_(0.0),
      maxDailyHours_(maxDailyHours),
      safetyRating_(safetyRating),
      assignedVehicleId_() {
    if (maxDailyHours_ <= 0.0 || maxDailyHours_ > 24.0) {
        throw InvalidLogisticsDataException(
            "Max daily driving hours must be in (0, 24]", "maxDailyHours");
    }
    if (safetyRating_ < 1.0 || safetyRating_ > 5.0) {
        throw InvalidLogisticsDataException(
            "Safety rating must be in [1.0, 5.0]", "safetyRating");
    }
}

double Driver::calculateMonthlySalary() const {
    const double safetyBonus = (safetyRating_ >= 4.5) ? 150.0 : 0.0;
    const double adrBonus = license_.adrEndorsed() ? 200.0 : 0.0;
    return Employee::calculateMonthlySalary() + safetyBonus + adrBonus;
}

void Driver::assignVehicle(const Vehicle& vehicle, int currentYear) {
    license_.validateForYear(employeeId(), currentYear);
    if (vehicle.inMaintenance()) {
        throw MaintenanceRequiredException(vehicle.vehicleId(), vehicle.odometerKm());
    }
    const bool requiresHeavyLicense =
        (dynamic_cast<const Truck*>(&vehicle) != nullptr) ||
        (dynamic_cast<const RefrigeratedTruck*>(&vehicle) != nullptr);
    if (requiresHeavyLicense && !license_.canOperateHeavyTruck()) {
        throw DriverLicenseExpiredException(employeeId(), license_.licenseNumber());
    }
    assignedVehicleId_ = vehicle.vehicleId();
}

void Driver::logDrivingHours(double hours) {
    if (hours <= 0.0) {
        throw InvalidLogisticsDataException("Driving hours must be positive", "hours");
    }
    if (drivenHoursToday_ + hours > maxDailyHours_) {
        throw InvalidLogisticsDataException(
            "Daily driving hours limit exceeded", "hours");
    }
    drivenHoursToday_ += hours;
}

void Driver::restResetHours() {
    drivenHoursToday_ = 0.0;
}

void Driver::updateSafetyRating(double tripScore) {
    if (tripScore < 1.0 || tripScore > 5.0) {
        throw InvalidLogisticsDataException(
            "Trip safety score must be in [1.0, 5.0]", "tripScore");
    }
    safetyRating_ = 0.8 * safetyRating_ + 0.2 * tripScore;
}

// ============================================================================
// Dispatcher
// ============================================================================

Dispatcher::Dispatcher(const std::string& employeeId,
                       const std::string& fullName,
                       double baseSalary,
                       int yearsOfExperience,
                       const std::string& shiftZone)
    : Employee(employeeId, fullName, "Dispatcher", baseSalary, yearsOfExperience, false),
      shiftZone_(shiftZone),
      managedRoutesCount_(0),
      activeAlertsCount_(0) {
    if (shiftZone_.empty()) {
        throw InvalidLogisticsDataException("Shift zone must not be empty", "shiftZone");
    }
}

double Dispatcher::calculateMonthlySalary() const {
    return Employee::calculateMonthlySalary() +
           static_cast<double>(managedRoutesCount_) * 25.0 +
           static_cast<double>(activeAlertsCount_) * 10.0;
}

void Dispatcher::assignRouteToDriver(Driver& driver,
                                     const Route& route,
                                     const Vehicle& vehicle,
                                     int currentYear) {
    if (!route.isOpen()) {
        throw RouteUnavailableException(
            route.routeCode(), "Cannot assign closed route to driver");
    }
    driver.assignVehicle(vehicle, currentYear);
    ++managedRoutesCount_;
}

void Dispatcher::handleTrafficAlert(TrafficMonitor& monitor,
                                    double severityMultiplier,
                                    double currentHour) {
    monitor.reportIncident(severityMultiplier, currentHour);
    ++activeAlertsCount_;
}

// ============================================================================
// Logistician
// ============================================================================

Logistician::Logistician(const std::string& employeeId,
                         const std::string& fullName,
                         double baseSalary,
                         int yearsOfExperience,
                         const std::string& certificationCode)
    : Employee(employeeId, fullName, "Logistician", baseSalary, yearsOfExperience, false),
      certificationCode_(certificationCode),
      plannedShipmentsCount_(0),
      costSavingsPercent_(0.0) {
    if (certificationCode_.empty()) {
        throw InvalidLogisticsDataException(
            "Certification code must not be empty", "certificationCode");
    }
}

double Logistician::calculateMonthlySalary() const {
    return Employee::calculateMonthlySalary() +
           baseSalary() * (costSavingsPercent_ / 100.0) +
           static_cast<double>(plannedShipmentsCount_) * 15.0;
}

double Logistician::optimizeCargoConsolidation(const Cargo& cargo, const Vehicle& vehicle) {
    const double cargoWeight = cargo.dimensions().weightKg();
    if (cargoWeight > vehicle.maxPayloadKg()) {
        throw CargoOverloadException(
            vehicle.vehicleId(), cargoWeight, vehicle.maxPayloadKg());
    }

    const double utilizationPercent = (cargoWeight / vehicle.maxPayloadKg()) * 100.0;
    const double shipmentSavings = std::min(20.0, utilizationPercent * 0.15);

    const double prevTotal =
        costSavingsPercent_ * static_cast<double>(plannedShipmentsCount_);
    ++plannedShipmentsCount_;
    costSavingsPercent_ =
        (prevTotal + shipmentSavings) / static_cast<double>(plannedShipmentsCount_);

    return utilizationPercent;
}

double Logistician::evaluateRouteCostEfficiency(const Route& route,
                                                const Vehicle& vehicle,
                                                double fuelPricePerLiter) const {
    if (fuelPricePerLiter <= 0.0) {
        throw InvalidLogisticsDataException(
            "Fuel price per liter must be positive", "fuelPricePerLiter");
    }
    if (!route.isOpen()) {
        throw RouteUnavailableException(
            route.routeCode(), "Cannot evaluate cost efficiency of closed route");
    }

    const double totalDistanceKm = route.calculateTotalDistanceKm();
    if (totalDistanceKm <= 0.0) {
        throw InvalidLogisticsDataException(
            "Route total distance must be positive", "distanceKm");
    }

    const double fuelCost = vehicle.calculateFuelNeeded(totalDistanceKm) * fuelPricePerLiter;
    const double tollCost = route.calculateTollWithWeight(vehicle.maxPayloadKg());
    return (fuelCost + tollCost) / totalDistanceKm;
}

// ============================================================================
// Mechanic
// ============================================================================

Mechanic::Mechanic(const std::string& employeeId,
                   const std::string& fullName,
                   double baseSalary,
                   int yearsOfExperience,
                   const std::string& specialization,
                   int certificationGrade)
    : Employee(employeeId, fullName, "Mechanic", baseSalary, yearsOfExperience, false),
      specialization_(specialization),
      certificationGrade_(certificationGrade),
      completedRepairsCount_(0) {
    if (specialization_.empty()) {
        throw InvalidLogisticsDataException(
            "Mechanic specialization must not be empty", "specialization");
    }
    if (certificationGrade_ < 1 || certificationGrade_ > 6) {
        throw InvalidLogisticsDataException(
            "Certification grade must be in [1, 6]", "certificationGrade");
    }
}

double Mechanic::calculateMonthlySalary() const {
    return Employee::calculateMonthlySalary() +
           static_cast<double>(certificationGrade_) * 75.0 +
           static_cast<double>(completedRepairsCount_) * 30.0;
}

bool Mechanic::inspectVehicle(const Vehicle& vehicle, double serviceIntervalKm) const {
    if (serviceIntervalKm <= 0.0) {
        throw InvalidLogisticsDataException(
            "Service interval must be positive", "serviceIntervalKm");
    }
    return !vehicle.inMaintenance() && !vehicle.isMaintenanceDue(serviceIntervalKm);
}

double Mechanic::performRepair(Vehicle& vehicle, double laborHours) {
    if (laborHours <= 0.0) {
        throw InvalidLogisticsDataException("Labor hours must be positive", "laborHours");
    }
    vehicle.completeMaintenance();
    ++completedRepairsCount_;
    return (40.0 + static_cast<double>(certificationGrade_) * 10.0) * laborHours;
}

// ============================================================================
// SparePart
// ============================================================================

SparePart::SparePart(const std::string& partNumber,
                     const std::string& partName,
                     double unitCost,
                     int stockQuantity,
                     const std::string& compatibleCategory)
    : partNumber_(partNumber),
      partName_(partName),
      unitCost_(unitCost),
      stockQuantity_(stockQuantity),
      compatibleCategory_(compatibleCategory) {
    if (partNumber_.empty()) {
        throw InvalidLogisticsDataException("Part number must not be empty", "partNumber");
    }
    if (partName_.empty()) {
        throw InvalidLogisticsDataException("Part name must not be empty", "partName");
    }
    if (unitCost_ <= 0.0) {
        throw InvalidLogisticsDataException("Unit cost must be positive", "unitCost");
    }
    if (stockQuantity_ < 0) {
        throw InvalidLogisticsDataException(
            "Stock quantity cannot be negative", "stockQuantity");
    }
    if (compatibleCategory_.empty()) {
        throw InvalidLogisticsDataException(
            "Compatible category must not be empty", "compatibleCategory");
    }
}

double SparePart::consumeStock(int quantity) {
    if (quantity <= 0 || quantity > stockQuantity_) {
        throw InvalidLogisticsDataException(
            "Consume quantity must be in (0, stockQuantity]", "quantity");
    }
    stockQuantity_ -= quantity;
    return static_cast<double>(quantity) * unitCost_;
}

void SparePart::restock(int quantity) {
    if (quantity <= 0) {
        throw InvalidLogisticsDataException("Restock quantity must be positive", "quantity");
    }
    stockQuantity_ += quantity;
}

double SparePart::calculateTotalStockValue() const {
    return static_cast<double>(stockQuantity_) * unitCost_;
}

// ============================================================================
// MaintenanceRecord
// ============================================================================

MaintenanceRecord::MaintenanceRecord(const std::string& recordId,
                                     const std::string& vehicleId,
                                     const std::string& serviceType,
                                     double odometerAtServiceKm)
    : recordId_(recordId),
      vehicleId_(vehicleId),
      serviceType_(serviceType),
      odometerAtServiceKm_(odometerAtServiceKm),
      laborCost_(0.0),
      partsCost_(0.0),
      completed_(false) {
    if (recordId_.empty()) {
        throw InvalidLogisticsDataException(
            "Maintenance record ID must not be empty", "recordId");
    }
    if (vehicleId_.empty()) {
        throw InvalidLogisticsDataException("Vehicle ID must not be empty", "vehicleId");
    }
    if (serviceType_.empty()) {
        throw InvalidLogisticsDataException("Service type must not be empty", "serviceType");
    }
    if (odometerAtServiceKm_ < 0.0) {
        throw InvalidLogisticsDataException(
            "Odometer reading cannot be negative", "odometerAtServiceKm");
    }
}

void MaintenanceRecord::addSparePartUsage(SparePart& part, int quantity) {
    if (completed_) {
        throw InvalidLogisticsDataException(
            "Cannot add spare parts to a completed maintenance record", "completed");
    }
    partsCost_ += part.consumeStock(quantity);
}

double MaintenanceRecord::executeService(Mechanic& mechanic,
                                         Vehicle& vehicle,
                                         double laborHours) {
    if (completed_) {
        throw InvalidLogisticsDataException(
            "Maintenance service has already been completed", "completed");
    }
    if (vehicle.vehicleId() != vehicleId_) {
        throw InvalidLogisticsDataException(
            "Vehicle ID mismatch for maintenance record", "vehicleId");
    }
    laborCost_ = mechanic.performRepair(vehicle, laborHours);
    completed_ = true;
    return totalServiceCost();
}

double MaintenanceRecord::totalServiceCost() const {
    return laborCost_ + partsCost_;
}

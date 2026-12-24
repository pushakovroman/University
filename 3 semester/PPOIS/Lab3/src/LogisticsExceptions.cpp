/**
 * @file LogisticsExceptions.cpp
 * @brief Реализация иерархии исключений транспортно-логистической системы.
 */

#include "LogisticsExceptions.h"

#include <sstream>

LogisticsException::LogisticsException(const std::string& message,
                                       const std::string& category,
                                       int errorCode)
    : std::runtime_error(message), category_(category), errorCode_(errorCode) {}

std::string LogisticsException::formatErrorReport() const {
    std::ostringstream oss;
    oss << "[" << category_ << " #" << errorCode_ << "] " << what();
    return oss.str();
}

VehicleNotFoundException::VehicleNotFoundException(const std::string& vehicleId)
    : LogisticsException("Vehicle not found: " + vehicleId, "VEHICLE_NOT_FOUND", 2001),
      vehicleId_(vehicleId) {}

CargoOverloadException::CargoOverloadException(const std::string& entityId,
                                               double actualWeightKg,
                                               double maxCapacityKg)
    : LogisticsException("Capacity overload on " + entityId + ": " +
                             std::to_string(actualWeightKg) + " kg exceeds limit " +
                             std::to_string(maxCapacityKg) + " kg",
                         "CARGO_OVERLOAD", 2002),
      actualWeightKg_(actualWeightKg),
      maxCapacityKg_(maxCapacityKg) {}

InvalidLogisticsDataException::InvalidLogisticsDataException(const std::string& details,
                                                             const std::string& fieldName)
    : LogisticsException("Invalid logistics data (" + fieldName + "): " + details,
                         "INVALID_DATA", 2003),
      fieldName_(fieldName) {}

RouteUnavailableException::RouteUnavailableException(const std::string& routeCode,
                                                     const std::string& reason)
    : LogisticsException("Route unavailable [" + routeCode + "]: " + reason,
                         "ROUTE_UNAVAILABLE", 2004),
      routeCode_(routeCode) {}

TemperatureViolationException::TemperatureViolationException(double actualTempC,
                                                             double minTempC,
                                                             double maxTempC)
    : LogisticsException("Temperature violation: " + std::to_string(actualTempC) +
                             " C outside [" + std::to_string(minTempC) + ", " +
                             std::to_string(maxTempC) + "] C",
                         "TEMPERATURE_VIOLATION", 2005),
      actualTempC_(actualTempC),
      minTempC_(minTempC),
      maxTempC_(maxTempC) {}

WarehouseCapacityException::WarehouseCapacityException(const std::string& warehouseCode,
                                                       int maxCapacity)
    : LogisticsException("Warehouse capacity exceeded at " + warehouseCode +
                             " (limit: " + std::to_string(maxCapacity) + ")",
                         "WAREHOUSE_CAPACITY", 2006),
      warehouseCode_(warehouseCode),
      maxCapacity_(maxCapacity) {}

DriverLicenseExpiredException::DriverLicenseExpiredException(const std::string& driverId,
                                                             const std::string& licenseNumber)
    : LogisticsException("Driver " + driverId + " has invalid/expired license: " + licenseNumber,
                         "LICENSE_EXPIRED", 2007),
      driverId_(driverId),
      licenseNumber_(licenseNumber) {}

InsufficientBudgetException::InsufficientBudgetException(double requestedAmount,
                                                         double availableAmount)
    : LogisticsException("Insufficient funds: requested " + std::to_string(requestedAmount) +
                             ", available " + std::to_string(availableAmount),
                         "INSUFFICIENT_BUDGET", 2008),
      requestedAmount_(requestedAmount),
      availableAmount_(availableAmount) {}

CustomsClearanceException::CustomsClearanceException(const std::string& declarationNumber,
                                                     const std::string& reason)
    : LogisticsException("Customs clearance failed [" + declarationNumber + "]: " + reason,
                         "CUSTOMS_ERROR", 2009),
      declarationNumber_(declarationNumber) {}

MaintenanceRequiredException::MaintenanceRequiredException(const std::string& vehicleId,
                                                           double odometerKm)
    : LogisticsException("Maintenance required for vehicle " + vehicleId + " at " +
                             std::to_string(odometerKm) + " km",
                         "MAINTENANCE_REQUIRED", 2010),
      vehicleId_(vehicleId),
      odometerKm_(odometerKm) {}

OrderStatusException::OrderStatusException(const std::string& orderId,
                                           const std::string& currentStatus,
                                           const std::string& details)
    : LogisticsException("Order " + orderId + " (status: " + currentStatus + "): " + details,
                         "ORDER_STATUS_ERROR", 2011),
      orderId_(orderId),
      currentStatus_(currentStatus) {}

HazardousMaterialViolationException::HazardousMaterialViolationException(int hazardClass,
                                                                         const std::string& details)
    : LogisticsException("ADR violation for hazard class " + std::to_string(hazardClass) +
                             ": " + details,
                         "HAZMAT_VIOLATION", 2012),
      hazardClass_(hazardClass) {}

InsuranceExpiredException::InsuranceExpiredException(const std::string& policyNumber,
                                                     const std::string& details)
    : LogisticsException("Insurance policy " + policyNumber + " error: " + details,
                         "INSURANCE_EXPIRED", 2013),
      policyNumber_(policyNumber) {}

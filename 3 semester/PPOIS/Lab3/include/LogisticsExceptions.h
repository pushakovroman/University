/**
 * @file LogisticsExceptions.h
 * @brief Иерархия из 14 собственных классов исключений предметной области «Транспорт и логистика».
 */

#ifndef LOGISTICS_EXCEPTIONS_H
#define LOGISTICS_EXCEPTIONS_H

#include <stdexcept>
#include <string>

/**
 * @class LogisticsException
 * @brief Базовый класс исключений транспортно-логистической системы (код #2000).
 */
class LogisticsException : public std::runtime_error {
public:
    explicit LogisticsException(const std::string& message,
                                const std::string& category = "LOGISTICS_ERROR",
                                int errorCode = 2000);

    const std::string& category() const noexcept { return category_; }
    int errorCode() const noexcept { return errorCode_; }
    std::string formatErrorReport() const;

private:
    std::string category_;
    int errorCode_;
};

/**
 * @class VehicleNotFoundException
 * @brief Исключение: транспортное средство не найдено в автопарке (код #2001).
 */
class VehicleNotFoundException : public LogisticsException {
public:
    explicit VehicleNotFoundException(const std::string& vehicleId);
    const std::string& vehicleId() const noexcept { return vehicleId_; }

private:
    std::string vehicleId_;
};

/**
 * @class CargoOverloadException
 * @brief Исключение: превышена грузоподъёмность или вместимость транспорта/прицепа/стеллажа (код #2002).
 */
class CargoOverloadException : public LogisticsException {
public:
    CargoOverloadException(const std::string& entityId, double actualWeightKg, double maxCapacityKg);
    double actualWeightKg() const noexcept { return actualWeightKg_; }
    double maxCapacityKg() const noexcept { return maxCapacityKg_; }

private:
    double actualWeightKg_;
    double maxCapacityKg_;
};

/**
 * @class InvalidLogisticsDataException
 * @brief Исключение: некорректные входные данные доменного объекта (код #2003).
 */
class InvalidLogisticsDataException : public LogisticsException {
public:
    explicit InvalidLogisticsDataException(const std::string& details,
                                           const std::string& fieldName = "general");
    const std::string& fieldName() const noexcept { return fieldName_; }

private:
    std::string fieldName_;
};

/**
 * @class RouteUnavailableException
 * @brief Исключение: маршрут закрыт, заблокирован или не найден (код #2004).
 */
class RouteUnavailableException : public LogisticsException {
public:
    explicit RouteUnavailableException(const std::string& routeCode,
                                       const std::string& reason = "Route is unavailable");
    const std::string& routeCode() const noexcept { return routeCode_; }

private:
    std::string routeCode_;
};

/**
 * @class TemperatureViolationException
 * @brief Исключение: нарушение температурного режима перевозки или хранения груза (код #2005).
 */
class TemperatureViolationException : public LogisticsException {
public:
    TemperatureViolationException(double actualTempC, double minTempC, double maxTempC);
    double actualTempC() const noexcept { return actualTempC_; }
    double minTempC() const noexcept { return minTempC_; }
    double maxTempC() const noexcept { return maxTempC_; }

private:
    double actualTempC_;
    double minTempC_;
    double maxTempC_;
};

/**
 * @class WarehouseCapacityException
 * @brief Исключение: превышена вместимость склада, зоны хранения или занята рампа (код #2006).
 */
class WarehouseCapacityException : public LogisticsException {
public:
    WarehouseCapacityException(const std::string& warehouseCode, int maxCapacity);
    const std::string& warehouseCode() const noexcept { return warehouseCode_; }
    int maxCapacity() const noexcept { return maxCapacity_; }

private:
    std::string warehouseCode_;
    int maxCapacity_;
};

/**
 * @class DriverLicenseExpiredException
 * @brief Исключение: водительское удостоверение просрочено, не соответствует категории или лишено права управления (код #2007).
 */
class DriverLicenseExpiredException : public LogisticsException {
public:
    DriverLicenseExpiredException(const std::string& driverId, const std::string& licenseNumber);
    const std::string& driverId() const noexcept { return driverId_; }
    const std::string& licenseNumber() const noexcept { return licenseNumber_; }

private:
    std::string driverId_;
    std::string licenseNumber_;
};

/**
 * @class InsufficientBudgetException
 * @brief Исключение: недостаточно средств на счёте компании или превышен кредитный лимит клиента (код #2008).
 */
class InsufficientBudgetException : public LogisticsException {
public:
    InsufficientBudgetException(double requestedAmount, double availableAmount);
    double requestedAmount() const noexcept { return requestedAmount_; }
    double availableAmount() const noexcept { return availableAmount_; }

private:
    double requestedAmount_;
    double availableAmount_;
};

/**
 * @class CustomsClearanceException
 * @brief Исключение: отказ в таможенном оформлении груза (код #2009).
 */
class CustomsClearanceException : public LogisticsException {
public:
    CustomsClearanceException(const std::string& declarationNumber, const std::string& reason);
    const std::string& declarationNumber() const noexcept { return declarationNumber_; }

private:
    std::string declarationNumber_;
};

/**
 * @class MaintenanceRequiredException
 * @brief Исключение: транспортное средство находится в ремонте или просрочило плановое ТО (код #2010).
 */
class MaintenanceRequiredException : public LogisticsException {
public:
    MaintenanceRequiredException(const std::string& vehicleId, double odometerKm);
    const std::string& vehicleId() const noexcept { return vehicleId_; }
    double odometerKm() const noexcept { return odometerKm_; }

private:
    std::string vehicleId_;
    double odometerKm_;
};

/**
 * @class OrderStatusException
 * @brief Исключение: недопустимый переход статуса заказа, ненайденный заказ или переполнение расписания (код #2011).
 */
class OrderStatusException : public LogisticsException {
public:
    OrderStatusException(const std::string& orderId, const std::string& currentStatus,
                         const std::string& details = "Invalid order status transition");
    const std::string& orderId() const noexcept { return orderId_; }
    const std::string& currentStatus() const noexcept { return currentStatus_; }

private:
    std::string orderId_;
    std::string currentStatus_;
};

/**
 * @class HazardousMaterialViolationException
 * @brief Исключение: нарушение правил ДОПОГ (ADR) при перевозке или хранении опасного груза (код #2012).
 */
class HazardousMaterialViolationException : public LogisticsException {
public:
    HazardousMaterialViolationException(int hazardClass, const std::string& details);
    int hazardClass() const noexcept { return hazardClass_; }

private:
    int hazardClass_;
};

/**
 * @class InsuranceExpiredException
 * @brief Исключение: страховой полис истёк, неактивен или не покрывает убыток (код #2013).
 */
class InsuranceExpiredException : public LogisticsException {
public:
    InsuranceExpiredException(const std::string& policyNumber, const std::string& details);
    const std::string& policyNumber() const noexcept { return policyNumber_; }

private:
    std::string policyNumber_;
};

#endif // LOGISTICS_EXCEPTIONS_H

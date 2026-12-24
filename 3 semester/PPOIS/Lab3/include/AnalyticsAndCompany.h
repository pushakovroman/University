/**
 * @file AnalyticsAndCompany.h
 * @brief Топливная и эксплуатационная аналитика, калькулятор маршрутов, диспетчерский центр и фасад компании.
 * @details Содержит 5 доменных классов: FuelEfficiencyMetrics, FleetPerformanceReport,
 * RouteCostEstimator, DispatchCenter, LogisticsCompany.
 */

#ifndef LOGISTICS_ANALYTICS_AND_COMPANY_H
#define LOGISTICS_ANALYTICS_AND_COMPANY_H

#include "CargoAndCustoms.h"
#include "CustomerServiceAndComms.h"
#include "CustomersAndOrders.h"
#include "FinanceAndInsurance.h"
#include "FleetAndVehicles.h"
#include "GeoAndRouting.h"
#include "LogisticsExceptions.h"
#include "StaffAndMaintenance.h"
#include "Warehousing.h"
#include <string>
#include <vector>

class FuelEfficiencyMetrics {
public:
    FuelEfficiencyMetrics(const std::string& reportId = "FUEL-2026",
                          double fuelPricePerLiter = 1.65,
                          double co2KgPerLiter = 2.68);

    void recordTrip(double distanceKm, double fuelUsedLiters);
    double calculateAverageLitersPer100Km() const;
    double calculateFuelCostTotal() const;
    double calculateCarbonFootprintKg() const;

    const std::string& reportId() const noexcept { return reportId_; }
    double totalDistanceKm() const noexcept { return totalDistanceKm_; }
    double totalFuelLiters() const noexcept { return totalFuelLiters_; }
    double fuelPricePerLiter() const noexcept { return fuelPricePerLiter_; }
    double co2KgPerLiter() const noexcept { return co2KgPerLiter_; }

private:
    std::string reportId_;
    double totalDistanceKm_;
    double totalFuelLiters_;
    double fuelPricePerLiter_;
    double co2KgPerLiter_;
};

class FleetPerformanceReport {
public:
    explicit FleetPerformanceReport(const std::string& reportPeriod = "2026-Q2");

    void recordOrderOutcome(bool onTime, double orderRevenue, double loadFactorPercent);
    double calculateOnTimeRatePercent() const;
    double calculateRevenuePerOrder() const;
    bool isMeetingSla(double targetOnTimePercent = 90.0) const;

    const std::string& reportPeriod() const noexcept { return reportPeriod_; }
    int completedOrders() const noexcept { return completedOrders_; }
    int onTimeOrders() const noexcept { return onTimeOrders_; }
    double totalRevenue() const noexcept { return totalRevenue_; }
    double averageLoadFactorPercent() const noexcept { return averageLoadFactorPercent_; }

private:
    std::string reportPeriod_;
    int completedOrders_;
    int onTimeOrders_;
    double totalRevenue_;
    double averageLoadFactorPercent_;
};

class RouteCostEstimator {
public:
    RouteCostEstimator(double baseRatePerKm = 1.80,
                       double weightSurchargePerKg = 0.08,
                       double expressMultiplier = 1.45,
                       double hazmatFlatFee = 350.0);

    double estimateShipmentCost(const Cargo& cargo,
                                const Route& route,
                                const Vehicle& vehicle,
                                double fuelPricePerLiter) const;
    std::string compareRoutes(const Route& routeA,
                              const Route& routeB,
                              const Cargo& cargo,
                              const Vehicle& vehicle,
                              double fuelPricePerLiter) const;
    double calculateBreakEvenPrice(double totalDirectCost, double targetMarginPercent) const;

    double baseRatePerKm() const noexcept { return baseRatePerKm_; }
    double weightSurchargePerKg() const noexcept { return weightSurchargePerKg_; }
    double expressMultiplier() const noexcept { return expressMultiplier_; }
    double hazmatFlatFee() const noexcept { return hazmatFlatFee_; }

private:
    double baseRatePerKm_;
    double weightSurchargePerKg_;
    double expressMultiplier_;
    double hazmatFlatFee_;
};

class DispatchCenter {
public:
    DispatchCenter(const std::string& centerName = "Central Dispatch Hub",
                   const TrafficMonitor& trafficMonitor = TrafficMonitor(),
                   const NotificationService& notificationService = NotificationService());

    void registerRoute(const Route& route);
    const Route& findRouteByCode(const std::string& routeCode) const;
    double dispatchOrder(ShipmentOrder& order,
                         Vehicle& vehicle,
                         Driver& driver,
                         const Cargo& cargo,
                         const std::string& routeCode,
                         int currentYear);
    void reportCorridorDelay(double severityMultiplier, double currentHour);

    const std::string& centerName() const noexcept { return centerName_; }
    const std::vector<Route>& activeRoutes() const noexcept { return activeRoutes_; }
    const TrafficMonitor& trafficMonitor() const noexcept { return trafficMonitor_; }
    const NotificationService& notificationService() const noexcept { return notificationService_; }
    int activeDispatchesCount() const noexcept { return activeDispatchesCount_; }

private:
    std::string centerName_;
    std::vector<Route> activeRoutes_;
    TrafficMonitor trafficMonitor_;
    NotificationService notificationService_;
    int activeDispatchesCount_;
};

class LogisticsCompany {
public:
    LogisticsCompany(const std::string& companyName,
                     const Address& headquarters,
                     double initialBalance = 300000.0);

    void addWarehouse(const Warehouse& warehouse);
    ShipmentOrder createAndQuoteOrder(Customer& customer,
                                      const Cargo& cargo,
                                      const std::string& orderId,
                                      const std::string& routeCode,
                                      const Vehicle& vehicle);
    double executeShipmentWorkflow(const std::string& orderId,
                                   Vehicle& vehicle,
                                   Driver& driver,
                                   const Cargo& cargo,
                                   const InsurancePolicy& policy,
                                   const std::string& routeCode,
                                   int currentYear);
    Invoice settleOrderInvoice(const std::string& orderId,
                               const std::string& invoiceNumber,
                               const std::string& paymentId,
                               Customer& customer);
    double runMonthlyPayroll(const std::vector<Employee*>& staff);
    std::string generateExecutiveReport() const;

    const std::string& companyName() const noexcept { return companyName_; }
    const Address& headquarters() const noexcept { return headquarters_; }
    Fleet& fleet() noexcept { return fleet_; }
    const Fleet& fleet() const noexcept { return fleet_; }
    std::vector<Warehouse>& warehouses() noexcept { return warehouses_; }
    const std::vector<Warehouse>& warehouses() const noexcept { return warehouses_; }
    DeliverySchedule& schedule() noexcept { return schedule_; }
    const DeliverySchedule& schedule() const noexcept { return schedule_; }
    FinanceAccount& finance() noexcept { return finance_; }
    const FinanceAccount& finance() const noexcept { return finance_; }
    const TaxCalculator& taxCalculator() const noexcept { return taxCalculator_; }
    const PayrollManager& payrollManager() const noexcept { return payrollManager_; }
    const ProfitAnalyzer& profitAnalyzer() const noexcept { return profitAnalyzer_; }
    const FuelEfficiencyMetrics& fuelMetrics() const noexcept { return fuelMetrics_; }
    const FleetPerformanceReport& performanceReport() const noexcept { return performanceReport_; }
    CustomerSupportDesk& supportDesk() noexcept { return supportDesk_; }
    const CustomerSupportDesk& supportDesk() const noexcept { return supportDesk_; }
    DispatchCenter& dispatchCenter() noexcept { return dispatchCenter_; }
    const DispatchCenter& dispatchCenter() const noexcept { return dispatchCenter_; }

private:
    std::string companyName_;
    Address headquarters_;
    Fleet fleet_;
    std::vector<Warehouse> warehouses_;
    DeliverySchedule schedule_;
    FinanceAccount finance_;
    TaxCalculator taxCalculator_;
    PayrollManager payrollManager_;
    ProfitAnalyzer profitAnalyzer_;
    FuelEfficiencyMetrics fuelMetrics_;
    FleetPerformanceReport performanceReport_;
    CustomerSupportDesk supportDesk_;
    DispatchCenter dispatchCenter_;
};

#endif // LOGISTICS_ANALYTICS_AND_COMPANY_H

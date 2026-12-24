/**
 * @file AnalyticsAndCompany.cpp
 * @brief Реализация топливной и эксплуатационной аналитики, калькулятора маршрутов,
 * диспетчерского центра и фасада транспортно-логистической компании.
 */

#include "AnalyticsAndCompany.h"

#include <algorithm>
#include <iomanip>
#include <sstream>

// ============================================================================
// FuelEfficiencyMetrics
// ============================================================================

FuelEfficiencyMetrics::FuelEfficiencyMetrics(const std::string& reportId,
                                             double fuelPricePerLiter,
                                             double co2KgPerLiter)
    : reportId_(reportId),
      totalDistanceKm_(0.0),
      totalFuelLiters_(0.0),
      fuelPricePerLiter_(fuelPricePerLiter),
      co2KgPerLiter_(co2KgPerLiter) {
    if (reportId_.empty()) {
        throw InvalidLogisticsDataException("Fuel report ID cannot be empty", "reportId");
    }
    if (fuelPricePerLiter_ <= 0.0) {
        throw InvalidLogisticsDataException("Fuel price per liter must be positive",
                                            "fuelPricePerLiter");
    }
    if (co2KgPerLiter_ <= 0.0) {
        throw InvalidLogisticsDataException("CO2 emission factor must be positive",
                                            "co2KgPerLiter");
    }
}

void FuelEfficiencyMetrics::recordTrip(double distanceKm, double fuelUsedLiters) {
    if (distanceKm <= 0.0) {
        throw InvalidLogisticsDataException("Trip distance must be positive", "distanceKm");
    }
    if (fuelUsedLiters <= 0.0) {
        throw InvalidLogisticsDataException("Fuel used must be positive", "fuelUsedLiters");
    }
    totalDistanceKm_ += distanceKm;
    totalFuelLiters_ += fuelUsedLiters;
}

double FuelEfficiencyMetrics::calculateAverageLitersPer100Km() const {
    if (totalDistanceKm_ <= 0.0) {
        return 0.0;
    }
    return (totalFuelLiters_ / totalDistanceKm_) * 100.0;
}

double FuelEfficiencyMetrics::calculateFuelCostTotal() const {
    return totalFuelLiters_ * fuelPricePerLiter_;
}

double FuelEfficiencyMetrics::calculateCarbonFootprintKg() const {
    return totalFuelLiters_ * co2KgPerLiter_;
}

// ============================================================================
// FleetPerformanceReport
// ============================================================================

FleetPerformanceReport::FleetPerformanceReport(const std::string& reportPeriod)
    : reportPeriod_(reportPeriod),
      completedOrders_(0),
      onTimeOrders_(0),
      totalRevenue_(0.0),
      averageLoadFactorPercent_(0.0) {
    if (reportPeriod_.empty()) {
        throw InvalidLogisticsDataException("Report period cannot be empty", "reportPeriod");
    }
}

void FleetPerformanceReport::recordOrderOutcome(bool onTime,
                                                double orderRevenue,
                                                double loadFactorPercent) {
    if (orderRevenue < 0.0) {
        throw InvalidLogisticsDataException("Order revenue cannot be negative", "orderRevenue");
    }
    if (loadFactorPercent < 0.0 || loadFactorPercent > 100.0) {
        throw InvalidLogisticsDataException("Load factor percent must be in [0, 100]",
                                            "loadFactorPercent");
    }
    const double previousLoadSum =
        averageLoadFactorPercent_ * static_cast<double>(completedOrders_);
    ++completedOrders_;
    if (onTime) {
        ++onTimeOrders_;
    }
    totalRevenue_ += orderRevenue;
    averageLoadFactorPercent_ =
        (previousLoadSum + loadFactorPercent) / static_cast<double>(completedOrders_);
}

double FleetPerformanceReport::calculateOnTimeRatePercent() const {
    if (completedOrders_ == 0) {
        return 0.0;
    }
    return 100.0 * static_cast<double>(onTimeOrders_) / static_cast<double>(completedOrders_);
}

double FleetPerformanceReport::calculateRevenuePerOrder() const {
    if (completedOrders_ == 0) {
        return 0.0;
    }
    return totalRevenue_ / static_cast<double>(completedOrders_);
}

bool FleetPerformanceReport::isMeetingSla(double targetOnTimePercent) const {
    if (targetOnTimePercent < 0.0 || targetOnTimePercent > 100.0) {
        throw InvalidLogisticsDataException("Target SLA percent must be in [0, 100]",
                                            "targetOnTimePercent");
    }
    return calculateOnTimeRatePercent() >= targetOnTimePercent;
}

// ============================================================================
// RouteCostEstimator
// ============================================================================

RouteCostEstimator::RouteCostEstimator(double baseRatePerKm,
                                       double weightSurchargePerKg,
                                       double expressMultiplier,
                                       double hazmatFlatFee)
    : baseRatePerKm_(baseRatePerKm),
      weightSurchargePerKg_(weightSurchargePerKg),
      expressMultiplier_(expressMultiplier),
      hazmatFlatFee_(hazmatFlatFee) {
    if (baseRatePerKm_ <= 0.0) {
        throw InvalidLogisticsDataException("Base rate per km must be positive", "baseRatePerKm");
    }
    if (weightSurchargePerKg_ < 0.0) {
        throw InvalidLogisticsDataException("Weight surcharge per kg cannot be negative",
                                            "weightSurchargePerKg");
    }
    if (expressMultiplier_ < 1.0) {
        throw InvalidLogisticsDataException("Express multiplier must be >= 1.0",
                                            "expressMultiplier");
    }
    if (hazmatFlatFee_ < 0.0) {
        throw InvalidLogisticsDataException("Hazmat flat fee cannot be negative", "hazmatFlatFee");
    }
}

double RouteCostEstimator::estimateShipmentCost(const Cargo& cargo,
                                                const Route& route,
                                                const Vehicle& vehicle,
                                                double fuelPricePerLiter) const {
    if (!route.isOpen()) {
        throw RouteUnavailableException(route.routeCode(),
                                        "Route is closed for cost estimation");
    }
    if (fuelPricePerLiter <= 0.0) {
        throw InvalidLogisticsDataException("Fuel price per liter must be positive",
                                            "fuelPricePerLiter");
    }

    const double distanceKm = route.calculateTotalDistanceKm();
    const double cargoWeightKg = cargo.dimensions().weightKg();
    const double baseCost = distanceKm * baseRatePerKm_;
    const double weightCost = cargoWeightKg * weightSurchargePerKg_;
    const double fuelCost = vehicle.calculateFuelNeeded(distanceKm) * fuelPricePerLiter;
    const double tollCost =
        route.calculateTollWithWeight(vehicle.currentLoadKg() + cargoWeightKg);
    const double handlingFee = cargo.calculateHandlingFee();

    double totalCost = baseCost + weightCost + fuelCost + tollCost + handlingFee;
    if (dynamic_cast<const ExpressCargo*>(&cargo) != nullptr) {
        totalCost *= expressMultiplier_;
    }
    if (dynamic_cast<const HazardousCargo*>(&cargo) != nullptr) {
        totalCost += hazmatFlatFee_;
    }
    return totalCost;
}

std::string RouteCostEstimator::compareRoutes(const Route& routeA,
                                              const Route& routeB,
                                              const Cargo& cargo,
                                              const Vehicle& vehicle,
                                              double fuelPricePerLiter) const {
    const double costA = estimateShipmentCost(cargo, routeA, vehicle, fuelPricePerLiter);
    const double costB = estimateShipmentCost(cargo, routeB, vehicle, fuelPricePerLiter);

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    if (costA <= costB) {
        oss << routeA.routeCode() << " ($" << costA << " vs " << routeB.routeCode() << " $"
            << costB << ", savings: $" << (costB - costA) << ")";
    } else {
        oss << routeB.routeCode() << " ($" << costB << " vs " << routeA.routeCode() << " $"
            << costA << ", savings: $" << (costA - costB) << ")";
    }
    return oss.str();
}

double RouteCostEstimator::calculateBreakEvenPrice(double totalDirectCost,
                                                   double targetMarginPercent) const {
    if (totalDirectCost < 0.0) {
        throw InvalidLogisticsDataException("Total direct cost cannot be negative",
                                            "totalDirectCost");
    }
    if (targetMarginPercent < 0.0 || targetMarginPercent >= 100.0) {
        throw InvalidLogisticsDataException("Target margin percent must be in [0, 100)",
                                            "targetMarginPercent");
    }
    return totalDirectCost / (1.0 - targetMarginPercent / 100.0);
}

// ============================================================================
// DispatchCenter
// ============================================================================

DispatchCenter::DispatchCenter(const std::string& centerName,
                               const TrafficMonitor& trafficMonitor,
                               const NotificationService& notificationService)
    : centerName_(centerName),
      activeRoutes_(),
      trafficMonitor_(trafficMonitor),
      notificationService_(notificationService),
      activeDispatchesCount_(0) {
    if (centerName_.empty()) {
        throw InvalidLogisticsDataException("Dispatch center name cannot be empty", "centerName");
    }
}

void DispatchCenter::registerRoute(const Route& route) {
    activeRoutes_.push_back(route);
}

const Route& DispatchCenter::findRouteByCode(const std::string& routeCode) const {
    for (const Route& route : activeRoutes_) {
        if (route.routeCode() == routeCode) {
            return route;
        }
    }
    throw RouteUnavailableException(routeCode,
                                    "Route not found in dispatch center: " + centerName_);
}

double DispatchCenter::dispatchOrder(ShipmentOrder& order,
                                     Vehicle& vehicle,
                                     Driver& driver,
                                     const Cargo& cargo,
                                     const std::string& routeCode,
                                     int currentYear) {
    const Route& route = findRouteByCode(routeCode);
    if (!route.isOpen()) {
        throw RouteUnavailableException(routeCode, "Route is closed for dispatch");
    }
    if (vehicle.inMaintenance() || vehicle.isMaintenanceDue(15000.0)) {
        throw MaintenanceRequiredException(vehicle.vehicleId(), vehicle.odometerKm());
    }

    driver.assignVehicle(vehicle, currentYear);
    vehicle.loadCargo(cargo);
    order.assignResources(vehicle, driver.employeeId());
    order.transitionStatus("IN_TRANSIT");
    notificationService_.enqueueOrderAlert(order, "Dispatched on route " + routeCode, 3);
    ++activeDispatchesCount_;

    return route.estimateDurationHours(trafficMonitor_);
}

void DispatchCenter::reportCorridorDelay(double severityMultiplier, double currentHour) {
    trafficMonitor_.reportIncident(severityMultiplier, currentHour);
}

// ============================================================================
// LogisticsCompany
// ============================================================================

LogisticsCompany::LogisticsCompany(const std::string& companyName,
                                   const Address& headquarters,
                                   double initialBalance)
    : companyName_(companyName),
      headquarters_(headquarters),
      fleet_(companyName.empty() ? "Main Fleet" : (companyName + " Fleet"), headquarters.city()),
      warehouses_(),
      schedule_(),
      finance_("BY88LOGI0000123456789",
               initialBalance,
               initialBalance >= 20000.0 ? 20000.0 : std::max(0.0, initialBalance * 0.1)),
      taxCalculator_(),
      payrollManager_(),
      profitAnalyzer_(),
      fuelMetrics_(),
      performanceReport_(),
      supportDesk_(),
      dispatchCenter_() {
    if (companyName_.empty()) {
        throw InvalidLogisticsDataException("Company name cannot be empty", "companyName");
    }
}

void LogisticsCompany::addWarehouse(const Warehouse& warehouse) {
    warehouses_.push_back(warehouse);
}

ShipmentOrder LogisticsCompany::createAndQuoteOrder(Customer& customer,
                                                    const Cargo& cargo,
                                                    const std::string& orderId,
                                                    const std::string& routeCode,
                                                    const Vehicle& vehicle) {
    if (orderId.empty()) {
        throw InvalidLogisticsDataException("Order ID cannot be empty", "orderId");
    }
    const Route& route = dispatchCenter_.findRouteByCode(routeCode);
    RouteCostEstimator estimator;
    const double rawCost =
        estimator.estimateShipmentCost(cargo, route, vehicle, fuelMetrics_.fuelPricePerLiter());
    const double finalPrice = customer.applyLoyaltyForOrder(rawCost);

    if (!customer.canAffordOrder(finalPrice)) {
        throw InsufficientBudgetException(
            finalPrice, std::max(0.0, customer.creditLimit() - customer.balanceDue()));
    }

    customer.chargeAccount(finalPrice);
    ShipmentOrder order(orderId,
                        customer.customerId(),
                        cargo.cargoId(),
                        route.origin(),
                        route.destination(),
                        finalPrice);
    schedule_.scheduleOrder(order);
    return order;
}

double LogisticsCompany::executeShipmentWorkflow(const std::string& orderId,
                                                 Vehicle& vehicle,
                                                 Driver& driver,
                                                 const Cargo& cargo,
                                                 const InsurancePolicy& policy,
                                                 const std::string& routeCode,
                                                 int currentYear) {
    policy.validateActiveInYear(currentYear);
    ShipmentOrder& order = schedule_.findOrderById(orderId);
    dispatchCenter_.dispatchOrder(order, vehicle, driver, cargo, routeCode, currentYear);

    const Route& route = dispatchCenter_.findRouteByCode(routeCode);
    const double distanceKm = route.calculateTotalDistanceKm();
    const double fuelUsed = vehicle.driveDistance(distanceKm);
    fuelMetrics_.recordTrip(distanceKm, fuelUsed);

    const double fuelCost = fuelUsed * fuelMetrics_.fuelPricePerLiter();
    finance_.withdrawExpense(fuelCost);
    profitAnalyzer_.recordFinancials(0.0, fuelCost, 0.0, 0.0);

    const double rawLoadFactor = (vehicle.maxPayloadKg() > 0.0)
                                     ? (vehicle.currentLoadKg() / vehicle.maxPayloadKg()) * 100.0
                                     : 0.0;
    const double loadFactor = std::min(100.0, std::max(0.0, rawLoadFactor));

    vehicle.unloadAllCargo();
    order.transitionStatus("DELIVERED");
    performanceReport_.recordOrderOutcome(true, order.quotedPrice(), loadFactor);

    return fuelUsed;
}

Invoice LogisticsCompany::settleOrderInvoice(const std::string& orderId,
                                             const std::string& invoiceNumber,
                                             const std::string& paymentId,
                                             Customer& customer) {
    const ShipmentOrder& order = schedule_.findOrderById(orderId);
    const double subtotal = order.quotedPrice();
    const double vat = taxCalculator_.calculateVat(subtotal);
    Invoice invoice(invoiceNumber, order.orderId(), customer.customerId(), subtotal, vat);

    if (customer.balanceDue() + 1e-6 < invoice.calculateTotalDue() && vat > 0.0) {
        customer.chargeAccount(vat);
    }

    Payment payment(paymentId, invoiceNumber, invoice.calculateTotalDue());
    finance_.collectInvoicePayment(invoice, customer, payment);
    profitAnalyzer_.recordFinancials(subtotal, 0.0, 0.0, 0.0);

    return invoice;
}

double LogisticsCompany::runMonthlyPayroll(const std::vector<Employee*>& staff) {
    double available = std::max(0.0, finance_.companyBalance() - finance_.reserveMinimum());
    const double paid = payrollManager_.processPayroll(staff, available);
    if (paid > 0.0) {
        finance_.withdrawExpense(paid);
        profitAnalyzer_.recordFinancials(0.0, 0.0, 0.0, paid);
    }
    return paid;
}

std::string LogisticsCompany::generateExecutiveReport() const {
    double totalWarehouseInventoryKg = 0.0;
    for (const Warehouse& warehouse : warehouses_) {
        totalWarehouseInventoryKg += warehouse.calculateCurrentInventoryKg();
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "=================================================================\n"
        << "EXECUTIVE REPORT: " << companyName_ << "\n"
        << "Headquarters: " << headquarters_.formatFullAddress() << "\n"
        << "=================================================================\n"
        << "[Fleet & Warehousing]\n"
        << "  Fleet: " << fleet_.fleetName() << " (Hub: " << fleet_.activeHubCity() << ")\n"
        << "  Vehicles: " << fleet_.vehicles().size()
        << " | Trailers: " << fleet_.trailers().size()
        << " | Total Capacity: " << fleet_.calculateTotalFleetCapacityKg() << " kg\n"
        << "  Warehouses: " << warehouses_.size()
        << " | Current Inventory: " << totalWarehouseInventoryKg << " kg\n"
        << "[Operations & Dispatch]\n"
        << "  Dispatch Center: " << dispatchCenter_.centerName()
        << " | Registered Routes: " << dispatchCenter_.activeRoutes().size()
        << " | Dispatches: " << dispatchCenter_.activeDispatchesCount() << "\n"
        << "  Schedule (" << schedule_.operatingDate() << "): "
        << schedule_.activeOrders().size() << " orders ("
        << "CREATED=" << schedule_.countOrdersByStatus("CREATED")
        << ", ASSIGNED=" << schedule_.countOrdersByStatus("ASSIGNED")
        << ", IN_TRANSIT=" << schedule_.countOrdersByStatus("IN_TRANSIT")
        << ", DELIVERED=" << schedule_.countOrdersByStatus("DELIVERED")
        << ", CANCELLED=" << schedule_.countOrdersByStatus("CANCELLED") << ")\n"
        << "  Notifications: Sent=" << dispatchCenter_.notificationService().sentCount()
        << ", Pending=" << dispatchCenter_.notificationService().countPendingNotifications() << "\n"
        << "[Finance & Payroll]\n"
        << "  Account: " << finance_.accountNumber()
        << " | Balance: $" << finance_.companyBalance()
        << " | Reserve Ratio: " << finance_.calculateReserveRatio() << "x\n"
        << "  Total Revenue: $" << finance_.totalRevenue()
        << " | Total Expenses: $" << finance_.totalExpenses()
        << " | Payroll Paid YTD: $" << payrollManager_.totalPaidYtd() << "\n"
        << profitAnalyzer_.generateFinancialSummary(taxCalculator_) << "\n"
        << "[Fuel Efficiency & Emissions]\n"
        << "  Report ID: " << fuelMetrics_.reportId()
        << " | Distance: " << fuelMetrics_.totalDistanceKm() << " km"
        << " | Fuel Used: " << fuelMetrics_.totalFuelLiters() << " L\n"
        << "  Avg Consumption: " << fuelMetrics_.calculateAverageLitersPer100Km() << " L/100km"
        << " | Fuel Cost: $" << fuelMetrics_.calculateFuelCostTotal()
        << " | CO2: " << fuelMetrics_.calculateCarbonFootprintKg() << " kg\n"
        << "[Fleet Performance & SLA]\n"
        << "  Period: " << performanceReport_.reportPeriod()
        << " | Completed Orders: " << performanceReport_.completedOrders()
        << " | On-Time Rate: " << performanceReport_.calculateOnTimeRatePercent() << "%"
        << " | SLA (90%): " << (performanceReport_.isMeetingSla(90.0) ? "MET" : "MISSED") << "\n"
        << "  Avg Revenue/Order: $" << performanceReport_.calculateRevenuePerOrder()
        << " | Avg Load Factor: " << performanceReport_.averageLoadFactorPercent() << "%\n"
        << "[Customer Support]\n"
        << "  Desk: " << supportDesk_.deskName()
        << " | Feedbacks: " << supportDesk_.feedbacks().size()
        << " | Avg Rating: " << supportDesk_.calculateAverageRating() << "/5.00\n"
        << "  Damage Claims: " << supportDesk_.claims().size()
        << " | Open Tickets: " << supportDesk_.openTicketsCount() << "\n"
        << "=================================================================";
    return oss.str();
}

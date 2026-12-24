/**
 * @file test_logistics.cpp
 * @brief Исчерпывающий набор модульных и интеграционных тестов для предметной области
 *        «Транспорт и логистика» (55 доменных классов + 14 классов исключений).
 */

#include <UnitTest++/UnitTest++.h>

#include "AnalyticsAndCompany.h"
#include "CargoAndCustoms.h"
#include "CustomerServiceAndComms.h"
#include "CustomersAndOrders.h"
#include "FinanceAndInsurance.h"
#include "FleetAndVehicles.h"
#include "GeoAndRouting.h"
#include "LogisticsExceptions.h"
#include "StaffAndMaintenance.h"
#include "Warehousing.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace {

constexpr double kEps = 1e-6;
constexpr double kLooseEps = 1e-3;

Address makeMinskAddress() {
    return Address("Belarus", "Minsk", "Nezavisimosti Ave 10", "220030",
                   GeoCoordinate(53.9006, 27.5590, 220.0, "BY-HM"));
}

Address makeBrestAddress() {
    return Address("Belarus", "Brest", "Moskovskaya St 202", "224000",
                   GeoCoordinate(52.0976, 23.7341, 140.0, "BY-BR"));
}

Address makeWarsawAddress() {
    return Address("Poland", "Warsaw", "Marszalkowska 55", "00-676",
                   GeoCoordinate(52.2297, 21.0122, 110.0, "PL-MZ"));
}

Address makeBerlinAddress() {
    return Address("Germany", "Berlin", "Alexanderplatz 1", "10178",
                   GeoCoordinate(52.5200, 13.4050, 34.0, "DE-BE"));
}

bool containsText(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

} // namespace

// ============================================================================
// SUITE 1: Иерархия из 14 классов исключений (LogisticsExceptions)
// ============================================================================
SUITE(ExceptionsSuite) {

TEST(BaseLogisticsExceptionDefaultsAndCustom) {
    LogisticsException defEx("Base failure");
    CHECK_EQUAL("LOGISTICS_ERROR", defEx.category());
    CHECK_EQUAL(2000, defEx.errorCode());
    CHECK_EQUAL("Base failure", std::string(defEx.what()));
    CHECK_EQUAL("[LOGISTICS_ERROR #2000] Base failure", defEx.formatErrorReport());

    LogisticsException customEx("Custom failure", "CUSTOM_CAT", 2099);
    CHECK_EQUAL("CUSTOM_CAT", customEx.category());
    CHECK_EQUAL(2099, customEx.errorCode());
    CHECK_EQUAL("[CUSTOM_CAT #2099] Custom failure", customEx.formatErrorReport());

    // Проверка наследования от std::runtime_error
    bool caughtRuntime = false;
    try {
        throw customEx;
    } catch (const std::runtime_error& ex) {
        caughtRuntime = containsText(ex.what(), "Custom failure");
    }
    CHECK(caughtRuntime);
}

TEST(AllThirteenDerivedExceptionsPropertiesAndReport) {
    VehicleNotFoundException e1("TRK-404");
    CHECK_EQUAL(2001, e1.errorCode());
    CHECK_EQUAL("VEHICLE_NOT_FOUND", e1.category());
    CHECK_EQUAL("TRK-404", e1.vehicleId());
    CHECK(containsText(e1.what(), "TRK-404"));
    CHECK(containsText(e1.formatErrorReport(), "[VEHICLE_NOT_FOUND #2001]"));

    CargoOverloadException e2("TRK-01", 25000.0, 20000.0);
    CHECK_EQUAL(2002, e2.errorCode());
    CHECK_EQUAL("CARGO_OVERLOAD", e2.category());
    CHECK_CLOSE(25000.0, e2.actualWeightKg(), kEps);
    CHECK_CLOSE(20000.0, e2.maxCapacityKg(), kEps);
    CHECK(containsText(e2.formatErrorReport(), "[CARGO_OVERLOAD #2002]"));

    InvalidLogisticsDataException e3Default("Bad value");
    CHECK_EQUAL(2003, e3Default.errorCode());
    CHECK_EQUAL("INVALID_DATA", e3Default.category());
    CHECK_EQUAL("general", e3Default.fieldName());
    InvalidLogisticsDataException e3("Negative mass", "weightKg");
    CHECK_EQUAL("weightKg", e3.fieldName());
    CHECK(containsText(e3.formatErrorReport(), "weightKg"));

    RouteUnavailableException e4Default("RT-1");
    CHECK_EQUAL(2004, e4Default.errorCode());
    CHECK_EQUAL("ROUTE_UNAVAILABLE", e4Default.category());
    CHECK_EQUAL("RT-1", e4Default.routeCode());
    CHECK(containsText(e4Default.what(), "Route is unavailable"));
    RouteUnavailableException e4("RT-2", "Bridge closed");
    CHECK(containsText(e4.formatErrorReport(), "Bridge closed"));

    TemperatureViolationException e5(12.5, -5.0, 4.0);
    CHECK_EQUAL(2005, e5.errorCode());
    CHECK_EQUAL("TEMPERATURE_VIOLATION", e5.category());
    CHECK_CLOSE(12.5, e5.actualTempC(), kEps);
    CHECK_CLOSE(-5.0, e5.minTempC(), kEps);
    CHECK_CLOSE(4.0, e5.maxTempC(), kEps);
    CHECK(containsText(e5.formatErrorReport(), "[TEMPERATURE_VIOLATION #2005]"));

    WarehouseCapacityException e6("WH-MINSK", 50);
    CHECK_EQUAL(2006, e6.errorCode());
    CHECK_EQUAL("WAREHOUSE_CAPACITY", e6.category());
    CHECK_EQUAL("WH-MINSK", e6.warehouseCode());
    CHECK_EQUAL(50, e6.maxCapacity());
    CHECK(containsText(e6.formatErrorReport(), "[WAREHOUSE_CAPACITY #2006]"));

    DriverLicenseExpiredException e7("DRV-7", "BY-CE-777");
    CHECK_EQUAL(2007, e7.errorCode());
    CHECK_EQUAL("LICENSE_EXPIRED", e7.category());
    CHECK_EQUAL("DRV-7", e7.driverId());
    CHECK_EQUAL("BY-CE-777", e7.licenseNumber());
    CHECK(containsText(e7.formatErrorReport(), "[LICENSE_EXPIRED #2007]"));

    InsufficientBudgetException e8(15000.0, 5000.0);
    CHECK_EQUAL(2008, e8.errorCode());
    CHECK_EQUAL("INSUFFICIENT_BUDGET", e8.category());
    CHECK_CLOSE(15000.0, e8.requestedAmount(), kEps);
    CHECK_CLOSE(5000.0, e8.availableAmount(), kEps);
    CHECK(containsText(e8.formatErrorReport(), "[INSUFFICIENT_BUDGET #2008]"));

    CustomsClearanceException e9("DECL-01", "Invalid HS code");
    CHECK_EQUAL(2009, e9.errorCode());
    CHECK_EQUAL("CUSTOMS_ERROR", e9.category());
    CHECK_EQUAL("DECL-01", e9.declarationNumber());
    CHECK(containsText(e9.formatErrorReport(), "[CUSTOMS_ERROR #2009]"));

    MaintenanceRequiredException e10("TRK-99", 18500.0);
    CHECK_EQUAL(2010, e10.errorCode());
    CHECK_EQUAL("MAINTENANCE_REQUIRED", e10.category());
    CHECK_EQUAL("TRK-99", e10.vehicleId());
    CHECK_CLOSE(18500.0, e10.odometerKm(), kEps);
    CHECK(containsText(e10.formatErrorReport(), "[MAINTENANCE_REQUIRED #2010]"));

    OrderStatusException e11("ORD-11", "DELIVERED", "Cannot cancel");
    CHECK_EQUAL(2011, e11.errorCode());
    CHECK_EQUAL("ORDER_STATUS_ERROR", e11.category());
    CHECK_EQUAL("ORD-11", e11.orderId());
    CHECK_EQUAL("DELIVERED", e11.currentStatus());
    CHECK(containsText(e11.formatErrorReport(), "[ORDER_STATUS_ERROR #2011]"));

    HazardousMaterialViolationException e12(3, "No ADR permit");
    CHECK_EQUAL(2012, e12.errorCode());
    CHECK_EQUAL("HAZMAT_VIOLATION", e12.category());
    CHECK_EQUAL(3, e12.hazardClass());
    CHECK(containsText(e12.formatErrorReport(), "[HAZMAT_VIOLATION #2012]"));

    InsuranceExpiredException e13("POL-2020", "Expired");
    CHECK_EQUAL(2013, e13.errorCode());
    CHECK_EQUAL("INSURANCE_EXPIRED", e13.category());
    CHECK_EQUAL("POL-2020", e13.policyNumber());
    CHECK(containsText(e13.formatErrorReport(), "[INSURANCE_EXPIRED #2013]"));

    // Полиморфный перехват производного исключения по ссылке на базовый LogisticsException
    int caughtCode = 0;
    try {
        throw e13;
    } catch (const LogisticsException& base) {
        caughtCode = base.errorCode();
    }
    CHECK_EQUAL(2013, caughtCode);
}

} // SUITE(ExceptionsSuite)

// ============================================================================
// SUITE 2: География, адреса, контрольные точки, трафик, маршруты и GPS
// ============================================================================
SUITE(GeoAndRoutingSuite) {

TEST(GeoCoordinateCalculationsAndValidation) {
    GeoCoordinate def;
    CHECK_CLOSE(53.9006, def.latitude(), kEps);
    CHECK_CLOSE(27.5590, def.longitude(), kEps);
    CHECK_CLOSE(200.0, def.elevationMeters(), kEps);
    CHECK_EQUAL("BY-HM", def.regionCode());

    GeoCoordinate origin(0.0, 0.0, 0.0, "EQ-0");
    GeoCoordinate east(0.0, 1.0, 10.0, "EQ-E");
    GeoCoordinate north(1.0, 0.0, 10.0, "EQ-N");
    GeoCoordinate south(-1.0, 0.0, 10.0, "EQ-S");
    GeoCoordinate west(0.0, -1.0, 10.0, "EQ-W");

    CHECK_CLOSE(0.0, origin.distanceToKm(origin), kEps);
    CHECK_CLOSE(111.1949, origin.distanceToKm(east), 0.01);
    CHECK_CLOSE(111.1949, origin.distanceToKm(north), 0.01);

    CHECK(origin.isWithinRadiusKm(east, 112.0));
    CHECK(!origin.isWithinRadiusKm(east, 100.0));
    CHECK(origin.isWithinRadiusKm(origin, 0.0));

    CHECK_CLOSE(0.0, origin.calculateBearingDegrees(north), 0.01);
    CHECK_CLOSE(90.0, origin.calculateBearingDegrees(east), 0.01);
    CHECK_CLOSE(180.0, origin.calculateBearingDegrees(south), 0.01);
    CHECK_CLOSE(270.0, origin.calculateBearingDegrees(west), 0.01);
    CHECK_CLOSE(0.0, origin.calculateBearingDegrees(origin), kEps);

    const double nanVal = std::numeric_limits<double>::quiet_NaN();
    const double infVal = std::numeric_limits<double>::infinity();
    CHECK_THROW(GeoCoordinate(-90.1, 0.0, 0.0, "X"), InvalidLogisticsDataException);
    CHECK_THROW(GeoCoordinate(90.1, 0.0, 0.0, "X"), InvalidLogisticsDataException);
    CHECK_THROW(GeoCoordinate(nanVal, 0.0, 0.0, "X"), InvalidLogisticsDataException);
    CHECK_THROW(GeoCoordinate(0.0, -180.1, 0.0, "X"), InvalidLogisticsDataException);
    CHECK_THROW(GeoCoordinate(0.0, 180.1, 0.0, "X"), InvalidLogisticsDataException);
    CHECK_THROW(GeoCoordinate(0.0, infVal, 0.0, "X"), InvalidLogisticsDataException);
    CHECK_THROW(GeoCoordinate(0.0, 0.0, infVal, "X"), InvalidLogisticsDataException);
    CHECK_THROW(GeoCoordinate(0.0, 0.0, 0.0, ""), InvalidLogisticsDataException);
    CHECK_THROW(origin.isWithinRadiusKm(east, -1.0), InvalidLogisticsDataException);
    CHECK_THROW(origin.isWithinRadiusKm(east, nanVal), InvalidLogisticsDataException);
}

TEST(AddressBehaviorAndValidation) {
    Address minsk = makeMinskAddress();
    Address brest = makeBrestAddress();
    Address warsaw = makeWarsawAddress();

    CHECK_EQUAL("Belarus", minsk.country());
    CHECK_EQUAL("Minsk", minsk.city());
    CHECK_EQUAL("Nezavisimosti Ave 10", minsk.street());
    CHECK_EQUAL("220030", minsk.postalCode());
    CHECK_CLOSE(53.9006, minsk.coordinates().latitude(), kEps);

    CHECK(!minsk.isInternationalRelativeTo(brest));
    CHECK(minsk.isInternationalRelativeTo(warsaw));
    CHECK_EQUAL("220030, Belarus, Minsk, Nezavisimosti Ave 10", minsk.formatFullAddress());

    double distMinskWarsaw = minsk.distanceToAddressKm(warsaw);
    CHECK(distMinskWarsaw > 450.0 && distMinskWarsaw < 500.0);

    CHECK_THROW(Address("", "Minsk", "St 1", "220000"), InvalidLogisticsDataException);
    CHECK_THROW(Address("Belarus", "", "St 1", "220000"), InvalidLogisticsDataException);
    CHECK_THROW(Address("Belarus", "Minsk", "", "220000"), InvalidLogisticsDataException);
    CHECK_THROW(Address("Belarus", "Minsk", "St 1", ""), InvalidLogisticsDataException);
}

TEST(WaypointTrackingAndValidation) {
    Address minsk = makeMinskAddress();
    Address brest = makeBrestAddress();
    Address warsaw = makeWarsawAddress();

    Waypoint wpDomestic("WP-1", "Brest Terminal", brest, 5.0, true);
    CHECK_EQUAL("WP-1", wpDomestic.waypointId());
    CHECK_EQUAL("Brest Terminal", wpDomestic.name());
    CHECK_EQUAL("Brest", wpDomestic.address().city());
    CHECK_CLOSE(5.0, wpDomestic.plannedArrivalHour(), kEps);
    CHECK(wpDomestic.isMandatoryStop());
    CHECK(!wpDomestic.isVisited());
    CHECK(!wpDomestic.requiresCustomsCheck(minsk));

    CHECK_CLOSE(0.0, wpDomestic.calculateDelayHours(3.5), kEps);
    CHECK_CLOSE(2.5, wpDomestic.calculateDelayHours(7.5), kEps);
    CHECK_THROW(wpDomestic.calculateDelayHours(-0.5), InvalidLogisticsDataException);
    CHECK_THROW(wpDomestic.markVisited(-1.0), InvalidLogisticsDataException);

    wpDomestic.markVisited(6.0);
    CHECK(wpDomestic.isVisited());
    CHECK_CLOSE(0.0, wpDomestic.calculateDelayHours(12.0), kEps);

    Waypoint wpIntl("WP-2", "Warsaw Customs", warsaw, 9.0, false);
    CHECK(!wpIntl.isMandatoryStop());
    CHECK(wpIntl.requiresCustomsCheck(minsk));

    CHECK_THROW(Waypoint("", "Name", brest, 1.0), InvalidLogisticsDataException);
    CHECK_THROW(Waypoint("WP-3", "", brest, 1.0), InvalidLogisticsDataException);
    CHECK_THROW(Waypoint("WP-3", "Name", brest, -2.0), InvalidLogisticsDataException);
}

TEST(TrafficMonitorIncidentsAndTravelTime) {
    TrafficMonitor tm("M1-E30", 1.2, 80.0);
    CHECK_EQUAL("M1-E30", tm.corridorName());
    CHECK_CLOSE(1.2, tm.congestionFactor(), kEps);
    CHECK_CLOSE(80.0, tm.averageSpeedKmh(), kEps);
    CHECK(!tm.incidentActive());
    CHECK_CLOSE(0.0, tm.lastUpdatedHour(), kEps);

    CHECK_CLOSE(3.0, tm.estimateTravelTimeHours(200.0), kEps); // (200/80)*1.2

    tm.reportIncident(1.5, 10.5);
    CHECK(tm.incidentActive());
    CHECK_CLOSE(1.8, tm.congestionFactor(), kEps);
    CHECK_CLOSE(10.5, tm.lastUpdatedHour(), kEps);
    CHECK_CLOSE(4.5, tm.estimateTravelTimeHours(200.0), kEps);

    tm.clearIncident(14.0);
    CHECK(!tm.incidentActive());
    CHECK_CLOSE(1.0, tm.congestionFactor(), kEps);
    CHECK_CLOSE(14.0, tm.lastUpdatedHour(), kEps);
    CHECK_CLOSE(2.5, tm.estimateTravelTimeHours(200.0), kEps);

    CHECK_THROW(TrafficMonitor("", 1.0, 75.0), InvalidLogisticsDataException);
    CHECK_THROW(TrafficMonitor("M1", 0.9, 75.0), InvalidLogisticsDataException);
    CHECK_THROW(TrafficMonitor("M1", 1.0, 0.0), InvalidLogisticsDataException);
    CHECK_THROW(tm.reportIncident(1.0, 5.0), InvalidLogisticsDataException);
    CHECK_THROW(tm.reportIncident(1.5, -1.0), InvalidLogisticsDataException);
    CHECK_THROW(tm.clearIncident(-1.0), InvalidLogisticsDataException);
    CHECK_THROW(tm.estimateTravelTimeHours(-10.0), InvalidLogisticsDataException);
}

TEST(RouteWaypointsTollsAndAvailability) {
    Address minsk = makeMinskAddress();
    Address brest = makeBrestAddress();
    Address warsaw = makeWarsawAddress();
    Address berlin = makeBerlinAddress();

    Route route("RT-MBW", minsk, berlin, 500.0, 100.0, true);
    CHECK_EQUAL("RT-MBW", route.routeCode());
    CHECK_EQUAL("Minsk", route.origin().city());
    CHECK_EQUAL("Berlin", route.destination().city());
    CHECK_EQUAL(std::size_t{0}, route.waypoints().size());
    CHECK_CLOSE(500.0, route.distanceKm(), kEps);
    CHECK_CLOSE(100.0, route.tollCost(), kEps);
    CHECK(route.isOpen());
    CHECK_CLOSE(500.0, route.calculateTotalDistanceKm(), kEps);

    // Добавляем промежуточные точки — сумма сегментов превышает базовые 500 км
    route.addWaypoint(Waypoint("WP-B", "Brest", brest, 4.0));
    route.addWaypoint(Waypoint("WP-W", "Warsaw", warsaw, 8.0));
    CHECK_EQUAL(std::size_t{2}, route.waypoints().size());
    double expectedSegments = minsk.distanceToAddressKm(brest) +
                              brest.distanceToAddressKm(warsaw) +
                              warsaw.distanceToAddressKm(berlin);
    CHECK_CLOSE(expectedSegments, route.calculateTotalDistanceKm(), kLooseEps);

    // Проверка ветки std::max(distanceKm_, segmentSum), где базовое расстояние больше суммы сегментов
    Route longBaseRoute("RT-LONG", minsk, brest, 2000.0, 50.0);
    longBaseRoute.addWaypoint(Waypoint("WP-B2", "Brest", brest, 5.0));
    CHECK_CLOSE(2000.0, longBaseRoute.calculateTotalDistanceKm(), kEps);

    // Оценка длительности при открытом и закрытом маршруте
    TrafficMonitor tm("E30", 1.0, 100.0);
    CHECK_CLOSE(expectedSegments / 100.0, route.estimateDurationHours(tm), kLooseEps);

    route.closeRoute();
    CHECK(!route.isOpen());
    CHECK_THROW(route.estimateDurationHours(tm), RouteUnavailableException);
    route.reopenRoute();
    CHECK(route.isOpen());

    // Расчёт дорожных сборов для лёгкого (<= 12000 кг) и тяжёлого (> 12000 кг) транспорта
    CHECK_CLOSE(100.0, route.calculateTollWithWeight(12000.0), kEps);
    CHECK_CLOSE(100.0 * (1.25 + 5.0 * 0.02), route.calculateTollWithWeight(17000.0), kEps);
    CHECK_THROW(route.calculateTollWithWeight(0.0), InvalidLogisticsDataException);
    CHECK_THROW(route.calculateTollWithWeight(-500.0), InvalidLogisticsDataException);

    CHECK_THROW(Route("", minsk, berlin, 500.0, 10.0), InvalidLogisticsDataException);
    CHECK_THROW(Route("RT-X", minsk, berlin, 0.0, 10.0), InvalidLogisticsDataException);
    CHECK_THROW(Route("RT-X", minsk, berlin, 500.0, -1.0), InvalidLogisticsDataException);
}

TEST(GPSTrackerTelemetryBatteryAndSpeeding) {
    Address minsk = makeMinskAddress();
    Address warsaw = makeWarsawAddress();

    GPSTracker gps("GPS-01", minsk.coordinates(), 50.0);
    CHECK_EQUAL("GPS-01", gps.trackerId());
    CHECK_CLOSE(50.0, gps.batteryPercent(), kEps);
    CHECK_CLOSE(0.0, gps.speedKmh(), kEps);
    CHECK(gps.signalActive());

    gps.updateTelemetry(GeoCoordinate(53.0, 25.0, 180.0, "BY-MID"), 95.0);
    CHECK_CLOSE(53.0, gps.currentPosition().latitude(), kEps);
    CHECK_CLOSE(95.0, gps.speedKmh(), kEps);
    CHECK(gps.isSpeeding(90.0));
    CHECK(!gps.isSpeeding(100.0));
    CHECK(gps.distanceToDestinationKm(warsaw) > 200.0);

    // Частичный расход батареи (10 ч * 2.5% = 25%)
    gps.consumeBattery(10.0);
    CHECK_CLOSE(25.0, gps.batteryPercent(), kEps);
    CHECK(gps.signalActive());

    // Полный разряд батареи -> потеря сигнала
    gps.consumeBattery(15.0);
    CHECK_CLOSE(0.0, gps.batteryPercent(), kEps);
    CHECK(!gps.signalActive());
    CHECK_THROW(gps.updateTelemetry(warsaw.coordinates(), 60.0), InvalidLogisticsDataException);

    // Граничный случай: батарея изначально 0%
    GPSTracker deadGps("GPS-DEAD", minsk.coordinates(), 0.0);
    CHECK(!deadGps.signalActive());

    CHECK_THROW(GPSTracker("", minsk.coordinates(), 100.0), InvalidLogisticsDataException);
    CHECK_THROW(GPSTracker("GPS-X", minsk.coordinates(), -1.0), InvalidLogisticsDataException);
    CHECK_THROW(GPSTracker("GPS-X", minsk.coordinates(), 101.0), InvalidLogisticsDataException);
    CHECK_THROW(gps.updateTelemetry(minsk.coordinates(), -5.0), InvalidLogisticsDataException);
    CHECK_THROW(gps.consumeBattery(-1.0), InvalidLogisticsDataException);
    CHECK_THROW(gps.isSpeeding(0.0), InvalidLogisticsDataException);
}

} // SUITE(GeoAndRoutingSuite)

// ============================================================================
// SUITE 3: Грузы, полиморфизм и таможенное оформление (CargoAndCustoms)
// ============================================================================
SUITE(CargoAndCustomsSuite) {

TEST(CargoDimensionsVolumeAndContainerFit) {
    CargoDimensions box(100.0, 80.0, 50.0, 200.0);
    CHECK_CLOSE(100.0, box.lengthCm(), kEps);
    CHECK_CLOSE(80.0, box.widthCm(), kEps);
    CHECK_CLOSE(50.0, box.heightCm(), kEps);
    CHECK_CLOSE(200.0, box.weightKg(), kEps);
    CHECK_CLOSE(0.4, box.calculateVolumeCubicMeters(), kEps);
    CHECK_CLOSE(80.0, box.calculateVolumetricWeightKg(), kEps);

    CargoDimensions container(120.0, 100.0, 100.0, 500.0);
    CHECK(box.fitsInContainer(container));
    CHECK(!box.fitsInContainer(CargoDimensions(90.0, 100.0, 100.0, 500.0)));
    CHECK(!box.fitsInContainer(CargoDimensions(120.0, 70.0, 100.0, 500.0)));
    CHECK(!box.fitsInContainer(CargoDimensions(120.0, 100.0, 40.0, 500.0)));
    CHECK(!box.fitsInContainer(CargoDimensions(120.0, 100.0, 100.0, 150.0)));

    CHECK_THROW(CargoDimensions(0.0, 80.0, 50.0, 10.0), InvalidLogisticsDataException);
    CHECK_THROW(CargoDimensions(100.0, -1.0, 50.0, 10.0), InvalidLogisticsDataException);
    CHECK_THROW(CargoDimensions(100.0, 80.0, 0.0, 10.0), InvalidLogisticsDataException);
    CHECK_THROW(CargoDimensions(100.0, 80.0, 50.0, -5.0), InvalidLogisticsDataException);
}

TEST(BaseCargoHandlingRiskAndInsurance) {
    CargoDimensions dims(100.0, 80.0, 50.0, 200.0);
    Cargo cargo("CRG-01", "Industrial Valves", dims, 10000.0, 2, false);

    CHECK_EQUAL("CRG-01", cargo.cargoId());
    CHECK_EQUAL("Industrial Valves", cargo.description());
    CHECK_CLOSE(200.0, cargo.dimensions().weightKg(), kEps);
    CHECK_CLOSE(10000.0, cargo.declaredValue(), kEps);
    CHECK_EQUAL(2, cargo.priorityLevel());
    CHECK(!cargo.isInsured());
    CHECK(!cargo.requiresSpecialTransport());

    // 25 + 200*0.4 + 10000*0.002 = 125
    CHECK_CLOSE(125.0, cargo.calculateHandlingFee(), kEps);
    // 10 + 1 + 5 + 10 = 26
    CHECK_CLOSE(26.0, cargo.assessRiskScore(), kEps);

    cargo.markInsured();
    CHECK(cargo.isInsured());
    CHECK_CLOSE(26.0 * 0.70, cargo.assessRiskScore(), kEps);

    // Ограничение оценки риска сверху (100.0)
    Cargo maxRisk("CRG-MAX", "Heavy High Value", CargoDimensions(200, 200, 200, 10000.0),
                  100000.0, 5, false);
    CHECK_CLOSE(100.0, maxRisk.assessRiskScore(), kEps);

    CHECK_THROW(Cargo("", "Desc", dims, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(Cargo("C1", "", dims, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(Cargo("C1", "Desc", dims, -1.0), InvalidLogisticsDataException);
    CHECK_THROW(Cargo("C1", "Desc", dims, 100.0, 0), InvalidLogisticsDataException);
    CHECK_THROW(Cargo("C1", "Desc", dims, 100.0, 6), InvalidLogisticsDataException);
}

TEST(FragileCargoSpecialHandlingAndPackaging) {
    CargoDimensions dims(80.0, 60.0, 60.0, 100.0);
    FragileCargo fragile("FRG-01", "Optical Lenses", dims, 20000.0, 2.0, "FoamCrate", 4, false);

    CHECK_CLOSE(2.0, fragile.maxGForce(), kEps);
    CHECK(!fragile.shockSensorInstalled());
    CHECK_EQUAL("FoamCrate", fragile.packagingType());
    CHECK_EQUAL(4, fragile.fragilityGrade());
    CHECK_EQUAL(3, fragile.priorityLevel());
    CHECK(fragile.requiresSpecialTransport());

    const double baseFee = 25.0 + 100.0 * 0.4 + 20000.0 * 0.002; // 105.0
    CHECK_CLOSE(baseFee + 4.0 * 18.0, fragile.calculateHandlingFee(), kEps);
    CHECK(fragile.verifyPackagingSafety(2.0));
    CHECK(!fragile.verifyPackagingSafety(2.2));

    fragile.installShockSensor();
    CHECK(fragile.shockSensorInstalled());
    CHECK_CLOSE(baseFee + 4.0 * 18.0 + 15.0, fragile.calculateHandlingFee(), kEps);
    // С датчиком удара предел 2.0 * 1.15 = 2.30 G
    CHECK(fragile.verifyPackagingSafety(2.25));
    CHECK(!fragile.verifyPackagingSafety(2.4));

    CHECK_THROW(fragile.verifyPackagingSafety(-0.1), InvalidLogisticsDataException);
    CHECK_THROW(FragileCargo("F", "D", dims, 100.0, 0.0, "Box", 3), InvalidLogisticsDataException);
    CHECK_THROW(FragileCargo("F", "D", dims, 100.0, 2.0, "", 3), InvalidLogisticsDataException);
    CHECK_THROW(FragileCargo("F", "D", dims, 100.0, 2.0, "Box", 0), InvalidLogisticsDataException);
    CHECK_THROW(FragileCargo("F", "D", dims, 100.0, 2.0, "Box", 6), InvalidLogisticsDataException);
}

TEST(PerishableCargoTemperatureAndShelfLife) {
    CargoDimensions dims(100.0, 100.0, 100.0, 500.0);
    PerishableCargo chilled("PER-01", "Vaccines", dims, 50000.0, 2.0, 8.0, 48.0);

    CHECK_CLOSE(2.0, chilled.minTempC(), kEps);
    CHECK_CLOSE(8.0, chilled.maxTempC(), kEps);
    CHECK_CLOSE(48.0, chilled.shelfLifeHours(), kEps);
    CHECK_CLOSE(0.0, chilled.elapsedHours(), kEps);
    CHECK(chilled.requiresSpecialTransport());

    const double baseFee = 25.0 + 500.0 * 0.4 + 50000.0 * 0.002; // 325.0
    const double coldSurcharge = 65.0 + 500.0 * 0.25;             // 190.0
    CHECK_CLOSE(baseFee + coldSurcharge, chilled.calculateHandlingFee(), kEps);

    // Глубокая заморозка (minTempC < 0) добавляет +25.0
    PerishableCargo frozen("PER-02", "Frozen Fish", dims, 50000.0, -18.0, -10.0, 72.0);
    CHECK_CLOSE(baseFee + coldSurcharge + 25.0, frozen.calculateHandlingFee(), kEps);

    // Температурный контроль
    chilled.checkTemperatureCompliance(2.0);
    chilled.checkTemperatureCompliance(5.0);
    chilled.checkTemperatureCompliance(8.0);
    CHECK_THROW(chilled.checkTemperatureCompliance(1.9), TemperatureViolationException);
    CHECK_THROW(chilled.checkTemperatureCompliance(8.5), TemperatureViolationException);
    CHECK_THROW(chilled.checkTemperatureCompliance(std::numeric_limits<double>::quiet_NaN()),
                InvalidLogisticsDataException);

    // Учёт времени в пути и истечение срока годности (зажатие в 0)
    CHECK_CLOSE(36.0, chilled.advanceTransitTime(12.0), kEps);
    CHECK_CLOSE(12.0, chilled.elapsedHours(), kEps);
    CHECK_CLOSE(0.0, chilled.advanceTransitTime(50.0), kEps);
    CHECK_CLOSE(62.0, chilled.elapsedHours(), kEps);
    CHECK_THROW(chilled.advanceTransitTime(0.0), InvalidLogisticsDataException);

    CHECK_THROW(PerishableCargo("P", "D", dims, 100.0, 5.0, 5.0, 10.0),
                InvalidLogisticsDataException);
    CHECK_THROW(PerishableCargo("P", "D", dims, 100.0, 8.0, 2.0, 10.0),
                InvalidLogisticsDataException);
    CHECK_THROW(PerishableCargo("P", "D", dims, 100.0, 2.0, 8.0, 0.0),
                InvalidLogisticsDataException);
}

TEST(HazardousCargoAdrComplianceAndSurcharge) {
    CargoDimensions dims(120.0, 100.0, 100.0, 1000.0);
    HazardousCargo haz("HAZ-01", "Flammable Solvent", dims, 30000.0, 3, "UN1203", true, true);

    CHECK_EQUAL(3, haz.hazardClass());
    CHECK_EQUAL("UN1203", haz.unCode());
    CHECK(haz.requiresEscort());
    CHECK(haz.adrCertificateValid());
    CHECK(haz.requiresSpecialTransport());

    const double baseFee = 25.0 + 1000.0 * 0.4 + 30000.0 * 0.002; // 485.0
    // 485 + 120 + (10-3)*25 + 150 = 930.0
    CHECK_CLOSE(baseFee + 120.0 + 7.0 * 25.0 + 150.0, haz.calculateHandlingFee(), kEps);
    haz.validateAdrCompliance();

    // Надбавка за расстояние (с сопровождением и без)
    const double expectedRate = 0.45 + 7.0 * 0.12;
    CHECK_CLOSE(200.0 * expectedRate + 200.0 * 0.50, haz.calculateHazardSurcharge(200.0), kEps);

    HazardousCargo hazNoEscort("HAZ-02", "Corrosive Acid", dims, 10000.0, 8, "UN1789", false, true);
    const double baseFee2 = 25.0 + 1000.0 * 0.4 + 10000.0 * 0.002;
    CHECK_CLOSE(baseFee2 + 120.0 + 2.0 * 25.0, hazNoEscort.calculateHandlingFee(), kEps);
    CHECK_CLOSE(100.0 * (0.45 + 2.0 * 0.12), hazNoEscort.calculateHazardSurcharge(100.0), kEps);
    hazNoEscort.validateAdrCompliance();

    // Нарушения ADR: просроченный сертификат и класс 1 без сопровождения
    HazardousCargo expiredAdr("HAZ-BAD1", "Gas", dims, 5000.0, 2, "UN1971", false, false);
    CHECK_THROW(expiredAdr.validateAdrCompliance(), HazardousMaterialViolationException);

    HazardousCargo explosiveNoEscort("HAZ-BAD2", "Explosive", dims, 5000.0, 1, "UN0081", false, true);
    CHECK_THROW(explosiveNoEscort.validateAdrCompliance(), HazardousMaterialViolationException);

    CHECK_THROW(haz.calculateHazardSurcharge(-10.0), InvalidLogisticsDataException);
    CHECK_THROW(HazardousCargo("H", "D", dims, 100.0, 0, "UN1000", false),
                InvalidLogisticsDataException);
    CHECK_THROW(HazardousCargo("H", "D", dims, 100.0, 10, "UN1000", false),
                InvalidLogisticsDataException);
    CHECK_THROW(HazardousCargo("H", "D", dims, 100.0, 3, "", false),
                InvalidLogisticsDataException);
}

TEST(ExpressCargoDeadlinesAndPenalties) {
    CargoDimensions dims(60.0, 40.0, 40.0, 50.0);
    ExpressCargo exp("EXP-01", "Server Blades", dims, 40000.0, 12.0, "SameDay", 75.0, true);

    CHECK_CLOSE(12.0, exp.maxDeliveryHours(), kEps);
    CHECK_EQUAL("SameDay", exp.expressTier());
    CHECK(exp.guaranteedSlot());
    CHECK_CLOSE(75.0, exp.penaltyPerLateHour(), kEps);
    CHECK(exp.requiresSpecialTransport());

    const double baseFee = 25.0 + 50.0 * 0.4 + 40000.0 * 0.002; // 125.0
    CHECK_CLOSE(baseFee * 1.45 + 40.0, exp.calculateHandlingFee(), kEps);

    ExpressCargo expNoSlot("EXP-02", "Docs", dims, 1000.0, 24.0, "NextDay", 20.0, false);
    const double baseFee2 = 25.0 + 50.0 * 0.4 + 1000.0 * 0.002;
    CHECK_CLOSE(baseFee2 * 1.45 + 15.0, expNoSlot.calculateHandlingFee(), kEps);

    CHECK(exp.canMeetDeadline(10.0));
    CHECK(exp.canMeetDeadline(12.0));
    CHECK(!exp.canMeetDeadline(12.5));

    CHECK_CLOSE(0.0, exp.calculateLatePenalty(12.0), kEps);
    CHECK_CLOSE(225.0, exp.calculateLatePenalty(15.0), kEps);

    CHECK_THROW(exp.calculateLatePenalty(-1.0), InvalidLogisticsDataException);
    CHECK_THROW(exp.canMeetDeadline(-0.5), InvalidLogisticsDataException);
    CHECK_THROW(ExpressCargo("E", "D", dims, 100.0, 0.0, "Tier", 10.0),
                InvalidLogisticsDataException);
    CHECK_THROW(ExpressCargo("E", "D", dims, 100.0, 10.0, "", 10.0),
                InvalidLogisticsDataException);
    CHECK_THROW(ExpressCargo("E", "D", dims, 100.0, 10.0, "Tier", -1.0),
                InvalidLogisticsDataException);
}

TEST(CargoPolymorphismThroughBasePointer) {
    CargoDimensions dims(80.0, 60.0, 50.0, 100.0);
    std::vector<std::unique_ptr<Cargo>> items;
    items.push_back(std::make_unique<Cargo>("C-BASE", "Plain", dims, 5000.0));
    items.push_back(std::make_unique<FragileCargo>("C-FRG", "Glass", dims, 5000.0, 1.5, "Crate", 3, true));
    items.push_back(std::make_unique<PerishableCargo>("C-PER", "Berries", dims, 5000.0, 1.0, 6.0, 24.0));
    items.push_back(std::make_unique<HazardousCargo>("C-HAZ", "Fuel", dims, 5000.0, 3, "UN1202", false, true));
    items.push_back(std::make_unique<ExpressCargo>("C-EXP", "Parts", dims, 5000.0, 8.0, "Air", 50.0, true));

    CHECK(!items[0]->requiresSpecialTransport());
    for (std::size_t i = 1; i < items.size(); ++i) {
        CHECK(items[i]->requiresSpecialTransport());
        CHECK(items[i]->calculateHandlingFee() > items[0]->calculateHandlingFee());
    }
}

TEST(CustomsDeclarationComplianceAndClearance) {
    Address minsk = makeMinskAddress();
    Address brest = makeBrestAddress();
    Address warsaw = makeWarsawAddress();
    Address berlin = makeBerlinAddress();
    CargoDimensions dims(100.0, 80.0, 80.0, 300.0);
    Cargo cargo("CRG-INTL", "Machinery", dims, 20000.0);

    CustomsDeclaration decl("DECL-2026-01", "CRG-INTL", "Belarus", "Poland", "847989", 12.5);
    CHECK_EQUAL("DECL-2026-01", decl.declarationNumber());
    CHECK_EQUAL("CRG-INTL", decl.cargoId());
    CHECK_EQUAL("Belarus", decl.originCountry());
    CHECK_EQUAL("Poland", decl.destinationCountry());
    CHECK_EQUAL("847989", decl.hsCode());
    CHECK_CLOSE(12.5, decl.dutyRatePercent(), kEps);
    CHECK(!decl.isCleared());

    CHECK_CLOSE(2500.0, decl.calculateCustomsDuty(cargo), kEps);
    decl.verifyCrossBorderCompliance(minsk, warsaw, cargo);
    CHECK_CLOSE(2500.0, decl.clearCustoms(minsk, warsaw, cargo), kEps);
    CHECK(decl.isCleared());

    // Негативные сценарии таможенного контроля
    CustomsDeclaration shortHs("DECL-HS", "CRG-INTL", "Belarus", "Poland", "84", 5.0);
    CHECK_THROW(shortHs.verifyCrossBorderCompliance(minsk, warsaw, cargo), CustomsClearanceException);

    CHECK_THROW(decl.verifyCrossBorderCompliance(minsk, brest, cargo), CustomsClearanceException);
    Cargo otherCargo("CRG-OTHER", "Other", dims, 1000.0);
    CHECK_THROW(decl.verifyCrossBorderCompliance(minsk, warsaw, otherCargo), CustomsClearanceException);
    CHECK_THROW(decl.verifyCrossBorderCompliance(berlin, warsaw, cargo), CustomsClearanceException);
    CHECK_THROW(decl.verifyCrossBorderCompliance(minsk, berlin, cargo), CustomsClearanceException);

    // Опасный груз на таможне: проверяется ADR через dynamic_cast
    HazardousCargo badHaz("CRG-HAZ", "Chemicals", dims, 15000.0, 3, "UN1203", false, false);
    CustomsDeclaration hazDecl("DECL-HAZ", "CRG-HAZ", "Belarus", "Poland", "290110", 10.0);
    CHECK_THROW(hazDecl.clearCustoms(minsk, warsaw, badHaz), HazardousMaterialViolationException);

    HazardousCargo goodHaz("CRG-HAZ", "Chemicals", dims, 15000.0, 3, "UN1203", false, true);
    CHECK_CLOSE(1500.0, hazDecl.clearCustoms(minsk, warsaw, goodHaz), kEps);

    // Валидация конструктора
    CHECK_THROW(CustomsDeclaration("", "C", "BY", "PL", "8479", 5.0), InvalidLogisticsDataException);
    CHECK_THROW(CustomsDeclaration("D", "", "BY", "PL", "8479", 5.0), InvalidLogisticsDataException);
    CHECK_THROW(CustomsDeclaration("D", "C", "", "PL", "8479", 5.0), InvalidLogisticsDataException);
    CHECK_THROW(CustomsDeclaration("D", "C", "BY", "", "8479", 5.0), InvalidLogisticsDataException);
    CHECK_THROW(CustomsDeclaration("D", "C", "BY", "PL", "8479", -1.0), InvalidLogisticsDataException);
    CHECK_THROW(CustomsDeclaration("D", "C", "BY", "PL", "8479", 101.0), InvalidLogisticsDataException);
}

} // SUITE(CargoAndCustomsSuite)

// ============================================================================
// SUITE 4: Автопарк, транспортные средства и прицепы (FleetAndVehicles)
// ============================================================================
SUITE(FleetAndVehiclesSuite) {

TEST(BaseVehicleOperationsFuelAndMaintenance) {
    Vehicle veh("VEH-01", "1234 AB-7", 5000.0, 200.0, 20.0, 1000.0, false);
    CHECK_EQUAL("VEH-01", veh.vehicleId());
    CHECK_EQUAL("1234 AB-7", veh.licensePlate());
    CHECK_CLOSE(5000.0, veh.maxPayloadKg(), kEps);
    CHECK_CLOSE(0.0, veh.currentLoadKg(), kEps);
    CHECK_CLOSE(200.0, veh.fuelCapacityLiters(), kEps);
    CHECK_CLOSE(200.0, veh.currentFuelLiters(), kEps);
    CHECK_CLOSE(20.0, veh.fuelConsumptionPer100Km(), kEps);
    CHECK_CLOSE(1000.0, veh.odometerKm(), kEps);
    CHECK_CLOSE(0.0, veh.lastServiceOdometerKm(), kEps);
    CHECK(!veh.inMaintenance());
    CHECK(!veh.isMaintenanceDue(15000.0));

    Cargo box("C-1", "Goods", CargoDimensions(100, 100, 100, 3000.0), 5000.0);
    veh.loadCargo(box);
    CHECK_CLOSE(3000.0, veh.currentLoadKg(), kEps);
    CHECK_THROW(veh.loadCargo(box), CargoOverloadException);
    veh.unloadAllCargo();
    CHECK_CLOSE(0.0, veh.currentLoadKg(), kEps);

    // Поездка, расход топлива и дозаправка с ограничением объёма бака
    CHECK_CLOSE(100.0, veh.calculateFuelNeeded(500.0), kEps);
    CHECK_CLOSE(100.0, veh.driveDistance(500.0), kEps);
    CHECK_CLOSE(100.0, veh.currentFuelLiters(), kEps);
    CHECK_CLOSE(1500.0, veh.odometerKm(), kEps);

    // Нехватка топлива на 600 км (нужно 120 л, в баке 100 л)
    CHECK_THROW(veh.driveDistance(600.0), InvalidLogisticsDataException);

    // Дозаправка с переливом: добавится ровно 100 л
    CHECK_CLOSE(100.0, veh.refuel(150.0), kEps);
    CHECK_CLOSE(200.0, veh.currentFuelLiters(), kEps);
    CHECK_CLOSE(0.0, veh.refuel(20.0), kEps);

    // Обслуживание и просроченное ТО
    veh.sendToMaintenance();
    CHECK(veh.inMaintenance());
    CHECK_THROW(veh.loadCargo(box), MaintenanceRequiredException);
    CHECK_THROW(veh.driveDistance(10.0), MaintenanceRequiredException);
    veh.completeMaintenance();
    CHECK(!veh.inMaintenance());
    CHECK_CLOSE(1500.0, veh.lastServiceOdometerKm(), kEps);

    Vehicle overdue("VEH-OLD", "9999 XX-7", 5000.0, 500.0, 20.0, 16000.0, false);
    CHECK(overdue.isMaintenanceDue(15000.0));
    CHECK_THROW(overdue.driveDistance(50.0), MaintenanceRequiredException);

    // Валидация параметров
    CHECK_THROW(Vehicle("", "AB-7", 1000, 100, 10), InvalidLogisticsDataException);
    CHECK_THROW(Vehicle("V", "", 1000, 100, 10), InvalidLogisticsDataException);
    CHECK_THROW(Vehicle("V", "AB", 0, 100, 10), InvalidLogisticsDataException);
    CHECK_THROW(Vehicle("V", "AB", 1000, 0, 10), InvalidLogisticsDataException);
    CHECK_THROW(Vehicle("V", "AB", 1000, 100, 0), InvalidLogisticsDataException);
    CHECK_THROW(Vehicle("V", "AB", 1000, 100, 10, -5.0), InvalidLogisticsDataException);
    CHECK_THROW(veh.calculateFuelNeeded(-1.0), InvalidLogisticsDataException);
    CHECK_THROW(veh.refuel(0.0), InvalidLogisticsDataException);
    CHECK_THROW(veh.driveDistance(0.0), InvalidLogisticsDataException);
    CHECK_THROW(veh.isMaintenanceDue(0.0), InvalidLogisticsDataException);
}

TEST(TruckAdrAndTrailerBehavior) {
    Truck adrTruck("TRK-ADR", "AA 7777-7", 20000.0, 800.0, 30.0, 4, true, true, 5000.0);
    Truck stdTruck("TRK-STD", "BB 1111-7", 18000.0, 700.0, 28.0, 3, false, false, 1000.0);

    CHECK_EQUAL(4, adrTruck.axleCount());
    CHECK(adrTruck.hasSleeperCab());
    CHECK(adrTruck.hasAdrPermit());
    CHECK(!adrTruck.trailerAttached());

    // Расход топлива с прицепом (+15%) и без
    CHECK_CLOSE(60.0, adrTruck.calculateFuelNeeded(200.0), kEps);
    adrTruck.attachTrailer();
    CHECK(adrTruck.trailerAttached());
    CHECK_CLOSE(69.0, adrTruck.calculateFuelNeeded(200.0), kEps);
    adrTruck.detachTrailer();
    CHECK(!adrTruck.trailerAttached());

    HazardousCargo haz("HAZ-T", "Fuel", CargoDimensions(100, 100, 100, 2000.0),
                       15000.0, 3, "UN1203", false, true);
    adrTruck.verifyAdrCargoEligibility(haz);
    adrTruck.loadCargo(haz);
    CHECK_CLOSE(2000.0, adrTruck.currentLoadKg(), kEps);

    // Обычный грузовик без ADR не может принять опасный груз
    CHECK_THROW(stdTruck.verifyAdrCargoEligibility(haz), HazardousMaterialViolationException);
    CHECK_THROW(stdTruck.loadCargo(haz), HazardousMaterialViolationException);

    // Обычный груз принимается без проблем
    Cargo regular("REG-T", "Steel", CargoDimensions(100, 100, 100, 1500.0), 5000.0);
    stdTruck.loadCargo(regular);
    CHECK_CLOSE(1500.0, stdTruck.currentLoadKg(), kEps);

    CHECK_THROW(Truck("T", "P", 10000, 500, 25, 1), InvalidLogisticsDataException);
}

TEST(DeliveryVanVolumeHazmatAndUrbanMetrics) {
    DeliveryVan van("VAN-01", "CC 2222-7", 1500.0, 90.0, 10.0, 12.0, true, true, 20);
    CHECK_CLOSE(12.0, van.cargoVolumeM3(), kEps);
    CHECK(van.urbanZoneApproved());
    CHECK(van.sideSlidingDoor());
    CHECK_EQUAL(20, van.maxStopsPerShift());
    CHECK(van.canEnterCityCenter());

    // Городской режим +8% топлива
    CHECK_CLOSE(10.8, van.calculateFuelNeeded(100.0), kEps);

    // Доставки за смену: 3.5 остановки/ч, ограничено maxStopsPerShift_ (20)
    CHECK_EQUAL(14, van.estimateUrbanDeliveries(4.0));
    CHECK_EQUAL(20, van.estimateUrbanDeliveries(10.0));
    CHECK_THROW(van.estimateUrbanDeliveries(-1.0), InvalidLogisticsDataException);

    // Фургон без боковой двери и без городского допуска
    DeliveryVan suburbanVan("VAN-02", "CC 3333-7", 1500.0, 90.0, 10.0, 10.0, false, false, 30);
    CHECK(!suburbanVan.canEnterCityCenter());
    CHECK_CLOSE(10.0, suburbanVan.calculateFuelNeeded(100.0), kEps);
    CHECK_EQUAL(10, suburbanVan.estimateUrbanDeliveries(4.0)); // floor(4 * 2.5) = 10

    // Проверка объёмного перегруза и запрета опасных грузов
    Cargo smallBox("VB-1", "Parcels", CargoDimensions(100, 100, 100, 400.0), 2000.0); // 1 m3
    van.loadCargo(smallBox);
    CHECK_CLOSE(400.0, van.currentLoadKg(), kEps);

    Cargo hugeBox("VB-HUGE", "Foam Blocks", CargoDimensions(300, 250, 200, 200.0), 1000.0); // 15 m3 > 12 m3
    CHECK_THROW(van.loadCargo(hugeBox), CargoOverloadException);

    HazardousCargo haz("VB-HAZ", "Spray", CargoDimensions(50, 50, 50, 20.0), 500.0, 2, "UN1950", false);
    CHECK_THROW(van.loadCargo(haz), HazardousMaterialViolationException);

    van.sendToMaintenance();
    CHECK(!van.canEnterCityCenter());

    CHECK_THROW(DeliveryVan("V", "P", 1000, 80, 10, 0.0), InvalidLogisticsDataException);
    CHECK_THROW(DeliveryVan("V", "P", 1000, 80, 10, 10.0, true, true, 0),
                InvalidLogisticsDataException);
}

TEST(RefrigeratedTruckCoolingAndPerishableSafety) {
    RefrigeratedTruck reefer("REEF-01", "DD 4444-7", 12000.0, 600.0, 25.0, 4.0, -20.0, 10.0, true);
    CHECK_CLOSE(4.0, reefer.currentTempC(), kEps);
    CHECK_CLOSE(-20.0, reefer.minSupportedTempC(), kEps);
    CHECK_CLOSE(10.0, reefer.maxSupportedTempC(), kEps);
    CHECK(reefer.coolingUnitActive());

    // Рефрижератор с активным охлаждением (+12% топлива)
    CHECK_CLOSE(28.0, reefer.calculateFuelNeeded(100.0), kEps);

    PerishableCargo dairy("PER-R1", "Milk", CargoDimensions(100, 100, 100, 2000.0), 8000.0, 2.0, 6.0, 36.0);
    reefer.verifyPerishableSafety(dairy);
    reefer.loadCargo(dairy);
    CHECK_CLOSE(2000.0, reefer.currentLoadKg(), kEps);

    // Несоответствие температуры для глубокой заморозки
    PerishableCargo iceCream("PER-R2", "Ice Cream", CargoDimensions(100, 100, 100, 500.0),
                             4000.0, -18.0, -12.0, 48.0);
    CHECK_THROW(reefer.loadCargo(iceCream), TemperatureViolationException);

    // Настройка температуры охлаждения
    reefer.adjustCoolingTemperature(-15.0);
    CHECK_CLOSE(-15.0, reefer.currentTempC(), kEps);
    reefer.loadCargo(iceCream);
    CHECK_CLOSE(2500.0, reefer.currentLoadKg(), kEps);

    CHECK_THROW(reefer.adjustCoolingTemperature(-25.0), TemperatureViolationException);
    CHECK_THROW(reefer.adjustCoolingTemperature(15.0), TemperatureViolationException);
    CHECK_THROW(reefer.adjustCoolingTemperature(std::numeric_limits<double>::quiet_NaN()),
                InvalidLogisticsDataException);

    // Запрет опасного груза в рефрижераторе
    HazardousCargo haz("HAZ-R", "Acid", CargoDimensions(50, 50, 50, 100.0), 1000.0, 8, "UN1789", false);
    CHECK_THROW(reefer.loadCargo(haz), HazardousMaterialViolationException);

    // Неактивная холодильная установка
    RefrigeratedTruck offReefer("REEF-OFF", "DD 5555-7", 10000.0, 500.0, 25.0, 4.0, -20.0, 10.0, false);
    CHECK(!offReefer.coolingUnitActive());
    CHECK_CLOSE(25.0, offReefer.calculateFuelNeeded(100.0), kEps);
    CHECK_THROW(offReefer.verifyPerishableSafety(dairy), TemperatureViolationException);
    // Обычный груз допустим даже при выключенной установке
    Cargo plain("PLN-R", "Boxes", CargoDimensions(100, 100, 100, 1000.0), 2000.0);
    offReefer.loadCargo(plain);
    CHECK_CLOSE(1000.0, offReefer.currentLoadKg(), kEps);

    CHECK_THROW(RefrigeratedTruck("R", "P", 10000, 500, 25, 0.0, 5.0, 5.0),
                InvalidLogisticsDataException);
    CHECK_THROW(RefrigeratedTruck("R", "P", 10000, 500, 25,
                                  std::numeric_limits<double>::infinity(), -10.0, 10.0),
                InvalidLogisticsDataException);
}

TEST(TrailerAndVehiclePolymorphism) {
    Truck truck("TRK-C", "EE 6666-7", 20000.0, 800.0, 30.0, 3, true, true);
    Trailer trailer("TRL-01", "Curtainsider", 24000.0, 13.6);

    CHECK_EQUAL("TRL-01", trailer.trailerId());
    CHECK_EQUAL("Curtainsider", trailer.trailerType());
    CHECK_CLOSE(24000.0, trailer.maxWeightKg(), kEps);
    CHECK_CLOSE(0.0, trailer.currentWeightKg(), kEps);
    CHECK_CLOSE(13.6, trailer.lengthMeters(), kEps);
    CHECK(!trailer.isCoupled());
    CHECK_CLOSE(24000.0, trailer.remainingCapacityKg(), kEps);

    trailer.coupleToTruck(truck);
    CHECK(trailer.isCoupled());
    CHECK(truck.trailerAttached());

    trailer.loadTrailerWeight(15000.0);
    CHECK_CLOSE(15000.0, trailer.currentWeightKg(), kEps);
    CHECK_CLOSE(9000.0, trailer.remainingCapacityKg(), kEps);
    CHECK_THROW(trailer.loadTrailerWeight(10000.0), CargoOverloadException);
    CHECK_THROW(trailer.loadTrailerWeight(0.0), InvalidLogisticsDataException);

    trailer.decoupleFromTruck(truck);
    CHECK(!trailer.isCoupled());
    CHECK(!truck.trailerAttached());

    // Полиморфный вызов через Vehicle*
    DeliveryVan van("VAN-P", "PP 1111-7", 1500.0, 90.0, 10.0, 10.0, true);
    RefrigeratedTruck reefer("REEF-P", "PP 2222-7", 10000.0, 500.0, 25.0, 4.0, -20.0, 10.0, true);
    std::vector<Vehicle*> vehicles = {&truck, &van, &reefer};
    CHECK_CLOSE(30.0, vehicles[0]->calculateFuelNeeded(100.0), kEps);
    CHECK_CLOSE(10.8, vehicles[1]->calculateFuelNeeded(100.0), kEps);
    CHECK_CLOSE(28.0, vehicles[2]->calculateFuelNeeded(100.0), kEps);

    CHECK_THROW(Trailer("", "Flatbed", 10000.0), InvalidLogisticsDataException);
    CHECK_THROW(Trailer("T1", "", 10000.0), InvalidLogisticsDataException);
    CHECK_THROW(Trailer("T1", "Flatbed", 0.0), InvalidLogisticsDataException);
    CHECK_THROW(Trailer("T1", "Flatbed", 10000.0, 0.0), InvalidLogisticsDataException);
}

TEST(FleetRegistrationLookupAndCargoMatching) {
    Fleet fleet("TransEuro Fleet", "Minsk");
    CHECK_EQUAL("TransEuro Fleet", fleet.fleetName());
    CHECK_EQUAL("Minsk", fleet.activeHubCity());
    CHECK_EQUAL(std::size_t{0}, fleet.vehicles().size());
    CHECK_EQUAL(std::size_t{0}, fleet.trailers().size());

    Truck maintTruck("TRK-M", "M-1", 20000.0, 800.0, 30.0, 3, true, true);
    maintTruck.sendToMaintenance();
    DeliveryVan smallVan("VAN-S", "V-1", 1000.0, 80.0, 10.0, 5.0, true);
    Truck plainTruck("TRK-P", "T-1", 15000.0, 700.0, 28.0, 3, true, false);
    Truck adrTruck("TRK-A", "T-2", 20000.0, 800.0, 30.0, 4, true, true);
    RefrigeratedTruck chilledReefer("REEF-CH", "R-1", 10000.0, 500.0, 25.0, 4.0, 0.0, 12.0, true);
    RefrigeratedTruck deepReefer("REEF-DP", "R-2", 12000.0, 600.0, 26.0, -18.0, -25.0, -5.0, true);

    fleet.registerVehicle(&maintTruck);
    fleet.registerVehicle(&smallVan);
    fleet.registerVehicle(&plainTruck);
    fleet.registerVehicle(&adrTruck);
    fleet.registerVehicle(&chilledReefer);
    fleet.registerVehicle(&deepReefer);
    fleet.addTrailer(Trailer("TRL-F1", "Reefer", 22000.0));

    CHECK_EQUAL(std::size_t{6}, fleet.vehicles().size());
    CHECK_EQUAL(std::size_t{1}, fleet.trailers().size());
    CHECK_CLOSE(20000.0 + 1000.0 + 15000.0 + 20000.0 + 10000.0 + 12000.0 + 22000.0,
                fleet.calculateTotalFleetCapacityKg(), kEps);

    CHECK(fleet.findVehicleById("TRK-A") == &adrTruck);
    CHECK_THROW(fleet.findVehicleById("MISSING-99"), VehicleNotFoundException);
    CHECK_THROW(fleet.registerVehicle(nullptr), InvalidLogisticsDataException);

    // 1. Малый обычный груз -> пропускает maintTruck, выбирает smallVan
    Cargo smallCargo("FC-1", "Small", CargoDimensions(100, 100, 100, 500.0), 1000.0); // 1 m3
    CHECK(fleet.findAvailableVehicleForCargo(smallCargo) == &smallVan);

    // 2. Объёмный лёгкий груз (8 m3 > 5 m3 smallVan) -> пропускает smallVan, выбирает plainTruck
    Cargo bulkyCargo("FC-2", "Bulky", CargoDimensions(200, 200, 200, 500.0), 1000.0); // 8 m3
    CHECK(fleet.findAvailableVehicleForCargo(bulkyCargo) == &plainTruck);

    // 3. Опасный груз -> пропускает van и plainTruck, выбирает adrTruck
    HazardousCargo hazCargo("FC-3", "Hazmat", CargoDimensions(100, 100, 100, 2000.0),
                            10000.0, 3, "UN1203", false, true);
    CHECK(fleet.findAvailableVehicleForCargo(hazCargo) == &adrTruck);

    // 4. Глубоко замороженный груз -> пропускает chilledReefer (0..12), выбирает deepReefer (-25..-5)
    PerishableCargo frozenCargo("FC-4", "Frozen", CargoDimensions(100, 100, 100, 1000.0),
                                8000.0, -20.0, -10.0, 48.0);
    CHECK(fleet.findAvailableVehicleForCargo(frozenCargo) == &deepReefer);

    // 5. Неподходящий груз (слишком тяжёлый или сверхнизкая температура) -> VehicleNotFoundException
    Cargo impossibleWeight("FC-5", "Massive", CargoDimensions(100, 100, 100, 50000.0), 50000.0);
    CHECK_THROW(fleet.findAvailableVehicleForCargo(impossibleWeight), VehicleNotFoundException);

    PerishableCargo cryoCargo("FC-6", "Cryo", CargoDimensions(100, 100, 100, 100.0),
                              9000.0, -80.0, -60.0, 24.0);
    CHECK_THROW(fleet.findAvailableVehicleForCargo(cryoCargo), VehicleNotFoundException);

    CHECK_THROW(Fleet("", "Minsk"), InvalidLogisticsDataException);
    CHECK_THROW(Fleet("Main", ""), InvalidLogisticsDataException);
}

} // SUITE(FleetAndVehiclesSuite)

// ============================================================================
// SUITE 5: Склады, зоны хранения, стеллажи, рампы и учёт (Warehousing)
// ============================================================================
SUITE(WarehousingSuite) {

TEST(StorageRackPlacementRemovalAndOverload) {
    StorageRack rack("RACK-A1", 1000.0, 2);
    CHECK_EQUAL("RACK-A1", rack.rackCode());
    CHECK_CLOSE(1000.0, rack.maxWeightKg(), kEps);
    CHECK_CLOSE(0.0, rack.currentWeightKg(), kEps);
    CHECK_EQUAL(2, rack.shelfLevels());
    CHECK_EQUAL(0, rack.occupiedShelves());
    CHECK_CLOSE(0.0, rack.utilizationPercent(), kEps);

    Cargo c1("SC-1", "Parts", CargoDimensions(80, 60, 50, 400.0), 3000.0);
    Cargo c2("SC-2", "Tools", CargoDimensions(80, 60, 50, 500.0), 4000.0);
    Cargo c3("SC-3", "Extra", CargoDimensions(50, 50, 50, 50.0), 500.0);
    Cargo heavy("SC-H", "Lead", CargoDimensions(80, 60, 50, 700.0), 5000.0);

    rack.placeCargo(c1);
    CHECK_EQUAL(1, rack.occupiedShelves());
    CHECK_CLOSE(40.0, rack.utilizationPercent(), kEps);
    CHECK_THROW(rack.placeCargo(heavy), CargoOverloadException);

    rack.placeCargo(c2);
    CHECK_EQUAL(2, rack.occupiedShelves());
    CHECK_CLOSE(90.0, rack.utilizationPercent(), kEps);
    // Все полки заняты -> WarehouseCapacityException
    CHECK_THROW(rack.placeCargo(c3), WarehouseCapacityException);

    rack.removeCargoWeight(400.0);
    CHECK_CLOSE(500.0, rack.currentWeightKg(), kEps);
    CHECK_EQUAL(1, rack.occupiedShelves());
    CHECK_THROW(rack.removeCargoWeight(0.0), InvalidLogisticsDataException);
    CHECK_THROW(rack.removeCargoWeight(600.0), InvalidLogisticsDataException);

    CHECK_THROW(StorageRack("", 1000.0, 2), InvalidLogisticsDataException);
    CHECK_THROW(StorageRack("R", 0.0, 2), InvalidLogisticsDataException);
    CHECK_THROW(StorageRack("R", 1000.0, 0), InvalidLogisticsDataException);
}

TEST(StorageZoneClimateHazmatAndCapacity) {
    StorageZone generalZone("Z-GEN", "General", 18.0, 1, false);
    CHECK_EQUAL("Z-GEN", generalZone.zoneCode());
    CHECK_EQUAL("General", generalZone.zoneType());
    CHECK_CLOSE(18.0, generalZone.targetTempC(), kEps);
    CHECK_EQUAL(1, generalZone.maxRacks());
    CHECK(!generalZone.hazmatCertified());
    CHECK_EQUAL(std::size_t{0}, generalZone.racks().size());

    generalZone.addRack(StorageRack("R-1", 600.0, 1));
    CHECK_EQUAL(std::size_t{1}, generalZone.racks().size());
    CHECK_THROW(generalZone.addRack(StorageRack("R-2", 600.0, 1)), WarehouseCapacityException);

    // Опасный груз в несертифицированной зоне -> HazardousMaterialViolationException
    HazardousCargo haz("HZ-Z", "Acid", CargoDimensions(50, 50, 50, 100.0), 2000.0, 8, "UN1789", false);
    CHECK_THROW(generalZone.storeCargoInZone(haz), HazardousMaterialViolationException);

    // Скоропортящийся груз при +18C -> TemperatureViolationException
    PerishableCargo chilled("PR-Z", "Cheese", CargoDimensions(50, 50, 50, 100.0), 2000.0, 2.0, 6.0, 48.0);
    CHECK_THROW(generalZone.validateZoneClimate(chilled), TemperatureViolationException);
    CHECK_THROW(generalZone.storeCargoInZone(chilled), TemperatureViolationException);

    // Успешное размещение обычного груза и переполнение зоны
    Cargo regular("RG-Z", "Books", CargoDimensions(50, 50, 50, 300.0), 1500.0);
    generalZone.storeCargoInZone(regular);
    CHECK_CLOSE(300.0, generalZone.calculateZoneLoadKg(), kEps);
    CHECK_THROW(generalZone.storeCargoInZone(regular), WarehouseCapacityException);

    // Сертифицированная холодная/ADR зона
    StorageZone specialZone("Z-SPEC", "ColdHazmat", 4.0, 2, true);
    specialZone.addRack(StorageRack("RS-1", 1000.0, 3));
    specialZone.validateZoneClimate(chilled);
    specialZone.storeCargoInZone(chilled);
    specialZone.storeCargoInZone(haz);
    CHECK_CLOSE(200.0, specialZone.calculateZoneLoadKg(), kEps);

    CHECK_THROW(StorageZone("", "General", 18.0, 2), InvalidLogisticsDataException);
    CHECK_THROW(StorageZone("Z", "", 18.0, 2), InvalidLogisticsDataException);
    CHECK_THROW(StorageZone("Z", "General", -105.0, 2), InvalidLogisticsDataException);
    CHECK_THROW(StorageZone("Z", "General", 105.0, 2), InvalidLogisticsDataException);
    CHECK_THROW(StorageZone("Z", "General", 18.0, 0), InvalidLogisticsDataException);
}

TEST(LoadingDockAssignmentAndThroughput) {
    LoadingDock dock(1, 18.5, 10.0);
    CHECK_EQUAL(1, dock.dockNumber());
    CHECK_CLOSE(18.5, dock.maxVehicleLengthM(), kEps);
    CHECK(!dock.isOccupied());
    CHECK_EQUAL("", dock.currentVehicleId());
    CHECK_CLOSE(10.0, dock.throughputTonsPerHour(), kEps);

    Truck truck1("TRK-D1", "AA 1111-7", 20000.0, 800.0, 30.0);
    Truck truck2("TRK-D2", "AA 2222-7", 20000.0, 800.0, 30.0);
    Truck broken("TRK-BRK", "AA 3333-7", 20000.0, 800.0, 30.0);
    broken.sendToMaintenance();

    CHECK_THROW(dock.assignVehicle(broken), MaintenanceRequiredException);
    dock.assignVehicle(truck1);
    CHECK(dock.isOccupied());
    CHECK_EQUAL("TRK-D1", dock.currentVehicleId());
    CHECK_THROW(dock.assignVehicle(truck2), WarehouseCapacityException);

    dock.releaseDock();
    CHECK(!dock.isOccupied());
    CHECK_EQUAL("", dock.currentVehicleId());

    CHECK_CLOSE(2.5, dock.estimateLoadingHours(25000.0), kEps);
    CHECK_CLOSE(0.0, dock.estimateLoadingHours(0.0), kEps);
    CHECK_THROW(dock.estimateLoadingHours(-10.0), InvalidLogisticsDataException);

    CHECK_THROW(LoadingDock(0, 18.0, 10.0), InvalidLogisticsDataException);
    CHECK_THROW(LoadingDock(1, 0.0, 10.0), InvalidLogisticsDataException);
    CHECK_THROW(LoadingDock(1, 18.0, 0.0), InvalidLogisticsDataException);
}

TEST(InventoryRecordStorageFeeAndInspection) {
    InventoryRecord rec("REC-1", "CRG-1", "WH-1", "Z-A", 10.0, false);
    CHECK_EQUAL("REC-1", rec.recordId());
    CHECK_EQUAL("CRG-1", rec.cargoId());
    CHECK_EQUAL("WH-1", rec.warehouseCode());
    CHECK_EQUAL("Z-A", rec.zoneCode());
    CHECK_CLOSE(10.0, rec.storedHours(), kEps);
    CHECK(!rec.isInspected());

    rec.incrementStorageTime(14.0);
    CHECK_CLOSE(24.0, rec.storedHours(), kEps);
    CHECK_CLOSE(36.0, rec.calculateStorageFee(1.5), kEps);
    rec.markInspected();
    CHECK(rec.isInspected());

    CHECK_THROW(rec.incrementStorageTime(0.0), InvalidLogisticsDataException);
    CHECK_THROW(rec.calculateStorageFee(-0.5), InvalidLogisticsDataException);
    CHECK_THROW(InventoryRecord("", "C", "W", "Z"), InvalidLogisticsDataException);
    CHECK_THROW(InventoryRecord("R", "", "W", "Z"), InvalidLogisticsDataException);
    CHECK_THROW(InventoryRecord("R", "C", "", "Z"), InvalidLogisticsDataException);
    CHECK_THROW(InventoryRecord("R", "C", "W", ""), InvalidLogisticsDataException);
    CHECK_THROW(InventoryRecord("R", "C", "W", "Z", -1.0), InvalidLogisticsDataException);
}

TEST(WarehouseReceivingAuditingAndDispatching) {
    Warehouse wh("WH-MSQ-1", "Minsk Hub", makeMinskAddress(), 1500.0);
    CHECK_EQUAL("WH-MSQ-1", wh.warehouseCode());
    CHECK_EQUAL("Minsk Hub", wh.name());
    CHECK_EQUAL("Minsk", wh.address().city());
    CHECK_CLOSE(1500.0, wh.maxTotalCapacityKg(), kEps);

    StorageZone zA("Z-A", "General", 18.0, 2, false);
    zA.addRack(StorageRack("R-A1", 2000.0, 3));
    wh.addStorageZone(zA);
    CHECK_THROW(wh.addStorageZone(zA), InvalidLogisticsDataException); // дубликат кода зоны

    StorageZone zB("Z-B", "Overflow", 18.0, 2, false);
    zB.addRack(StorageRack("R-B1", 100.0, 1));
    zB.addRack(StorageRack("R-B2", 500.0, 2));
    wh.addStorageZone(zB);

    wh.addLoadingDock(LoadingDock(1, 18.0, 12.0));
    CHECK_EQUAL(std::size_t{2}, wh.zones().size());
    CHECK_EQUAL(std::size_t{1}, wh.docks().size());

    Cargo c1("WC-1", "Electronics", CargoDimensions(80, 60, 60, 600.0), 15000.0);
    Cargo c2("WC-2", "Appliances", CargoDimensions(80, 60, 60, 700.0), 12000.0);
    Cargo c3("WC-3", "Overflow", CargoDimensions(80, 60, 60, 400.0), 5000.0);

    InventoryRecord r1 = wh.receiveCargo(c1, "Z-A");
    CHECK_EQUAL("REC-1", r1.recordId());
    CHECK_EQUAL("WC-1", r1.cargoId());
    InventoryRecord r2 = wh.receiveCargo(c2, "Z-A");
    CHECK_EQUAL("REC-2", r2.recordId());
    CHECK_CLOSE(1300.0, wh.calculateCurrentInventoryKg(), kEps);
    CHECK_EQUAL(std::size_t{2}, wh.records().size());

    // Превышение общей вместимости склада (1300 + 400 > 1500)
    CHECK_THROW(wh.receiveCargo(c3, "Z-A"), WarehouseCapacityException);
    // Несуществующая зона (берём лёгкий груз <= 200 кг)
    Cargo light("WC-L", "Light", CargoDimensions(30, 30, 30, 50.0), 500.0);
    CHECK_THROW(wh.receiveCargo(light, "Z-UNKNOWN"), InvalidLogisticsDataException);

    // Аудит записей: первый раз проверяет 2, повторный раз — 0
    CHECK_EQUAL(2, wh.auditAllRecords());
    CHECK_EQUAL(0, wh.auditAllRecords());
    CHECK(wh.records()[0].isInspected());

    // Отгрузка груза со склада в грузовик
    Truck truck("TRK-WH", "WH 1000-7", 10000.0, 500.0, 28.0);
    CHECK_THROW(wh.dispatchCargo("MISSING", c1, truck), InvalidLogisticsDataException);
    wh.dispatchCargo("WC-1", c1, truck);
    CHECK_CLOSE(600.0, truck.currentLoadKg(), kEps);
    CHECK_CLOSE(700.0, wh.calculateCurrentInventoryKg(), kEps);
    CHECK_EQUAL(std::size_t{1}, wh.records().size());

    // Приём и отгрузка груза из второй зоны Z-B (размещение на втором стеллаже R-B2)
    Cargo cB("WC-B", "Tools", CargoDimensions(60, 50, 50, 200.0), 3000.0);
    wh.receiveCargo(cB, "Z-B");
    CHECK_CLOSE(900.0, wh.calculateCurrentInventoryKg(), kEps);
    wh.dispatchCargo("WC-B", cB, truck);
    CHECK_CLOSE(800.0, truck.currentLoadKg(), kEps);
    CHECK_CLOSE(700.0, wh.calculateCurrentInventoryKg(), kEps);

    CHECK_THROW(Warehouse("", "Name", makeMinskAddress(), 1000.0), InvalidLogisticsDataException);
    CHECK_THROW(Warehouse("W", "", makeMinskAddress(), 1000.0), InvalidLogisticsDataException);
    CHECK_THROW(Warehouse("W", "Name", makeMinskAddress(), 0.0), InvalidLogisticsDataException);
}

} // SUITE(WarehousingSuite)

// ============================================================================
// SUITE 6: Персонал, водительские права, запчасти и ТО (StaffAndMaintenance)
// ============================================================================
SUITE(StaffAndMaintenanceSuite) {

TEST(DriverLicenseValidityCategoryAndPenaltyPoints) {
    DriverLicense lic("BY-CE-555", "CE", 2020, 2030, true, 2);
    CHECK_EQUAL("BY-CE-555", lic.licenseNumber());
    CHECK_EQUAL("CE", lic.category());
    CHECK_EQUAL(2020, lic.issueYear());
    CHECK_EQUAL(2030, lic.expiryYear());
    CHECK(lic.adrEndorsed());
    CHECK_EQUAL(2, lic.penaltyPoints());
    CHECK(lic.canOperateHeavyTruck());
    CHECK(lic.isValidInYear(2026));
    CHECK(!lic.isValidInYear(2019));
    CHECK(!lic.isValidInYear(2031));
    lic.validateForYear("DRV-1", 2026);

    CHECK_THROW(lic.validateForYear("DRV-1", 2031), DriverLicenseExpiredException);
    CHECK_THROW(lic.addPenaltyPoints(0), InvalidLogisticsDataException);

    // При достижении 12 штрафных баллов права становятся недействительными
    lic.addPenaltyPoints(10);
    CHECK_EQUAL(12, lic.penaltyPoints());
    CHECK(!lic.isValidInYear(2026));
    CHECK_THROW(lic.validateForYear("DRV-1", 2026), DriverLicenseExpiredException);

    // Проверка других категорий
    CHECK(DriverLicense("L1", "C", 2020, 2030).canOperateHeavyTruck());
    CHECK(DriverLicense("L2", "C1E", 2020, 2030).canOperateHeavyTruck());
    CHECK(!DriverLicense("L3", "B", 2020, 2030).canOperateHeavyTruck());

    CHECK_THROW(DriverLicense("", "CE", 2020, 2030), InvalidLogisticsDataException);
    CHECK_THROW(DriverLicense("L", "", 2020, 2030), InvalidLogisticsDataException);
    CHECK_THROW(DriverLicense("L", "CE", 0, 2030), InvalidLogisticsDataException);
    CHECK_THROW(DriverLicense("L", "CE", 2025, 2024), InvalidLogisticsDataException);
    CHECK_THROW(DriverLicense("L", "CE", 2020, 2030, false, -1), InvalidLogisticsDataException);
}

TEST(EmployeeBaseShiftsAndExperienceBonus) {
    Employee emp("EMP-01", "Ivan Petrov", "Coordinator", 2000.0, 5, false);
    CHECK_EQUAL("EMP-01", emp.employeeId());
    CHECK_EQUAL("Ivan Petrov", emp.fullName());
    CHECK_EQUAL("Coordinator", emp.role());
    CHECK_CLOSE(2000.0, emp.baseSalary(), kEps);
    CHECK_EQUAL(5, emp.yearsOfExperience());
    CHECK(!emp.isOnDuty());

    emp.startShift();
    CHECK(emp.isOnDuty());
    emp.endShift();
    CHECK(!emp.isOnDuty());

    // 5 лет * 2% = 10% надбавки
    CHECK_CLOSE(200.0, emp.calculateExperienceBonus(), kEps);
    CHECK_CLOSE(2200.0, emp.calculateMonthlySalary(), kEps);

    // Потолок надбавки за стаж — 30% (при 20 годах)
    Employee veteran("EMP-VET", "Sergey Volkov", "Lead", 3000.0, 20, true);
    CHECK_CLOSE(900.0, veteran.calculateExperienceBonus(), kEps);
    CHECK_CLOSE(3900.0, veteran.calculateMonthlySalary(), kEps);

    CHECK_THROW(Employee("", "N", "R", 1000.0), InvalidLogisticsDataException);
    CHECK_THROW(Employee("E", "", "R", 1000.0), InvalidLogisticsDataException);
    CHECK_THROW(Employee("E", "N", "", 1000.0), InvalidLogisticsDataException);
    CHECK_THROW(Employee("E", "N", "R", 0.0), InvalidLogisticsDataException);
    CHECK_THROW(Employee("E", "N", "R", 1000.0, -1), InvalidLogisticsDataException);
}

TEST(DriverVehicleAssignmentHoursAndSafetyRating) {
    DriverLicense ceAdr("BY-CE-01", "CE", 2020, 2030, true, 0);
    DriverLicense catB("BY-B-02", "B", 2020, 2030, false, 0);
    DriverLicense expired("BY-CE-OLD", "CE", 2015, 2020, false, 0);

    Driver drv("DRV-01", "Alexey Sidorov", 2500.0, 5, ceAdr, 9.0, 4.8);
    CHECK_EQUAL("Driver", drv.role());
    CHECK_EQUAL("BY-CE-01", drv.license().licenseNumber());
    CHECK_CLOSE(0.0, drv.drivenHoursToday(), kEps);
    CHECK_CLOSE(9.0, drv.maxDailyHours(), kEps);
    CHECK_CLOSE(4.8, drv.safetyRating(), kEps);
    CHECK_EQUAL("", drv.assignedVehicleId());

    // Зарплата: 2500 + 10%(250) + safety(150) + ADR(200) = 3100
    CHECK_CLOSE(3100.0, drv.calculateMonthlySalary(), kEps);

    Driver juniorDrv("DRV-02", "Denis Kozlov", 2000.0, 2, catB, 8.0, 4.2);
    // Без бонуса безопасности (< 4.5) и без ADR: 2000 + 80 = 2080
    CHECK_CLOSE(2080.0, juniorDrv.calculateMonthlySalary(), kEps);

    Truck truck("TRK-1", "AA 1001-7", 20000.0, 800.0, 30.0);
    RefrigeratedTruck reefer("REEF-1", "AA 1002-7", 12000.0, 600.0, 25.0);
    DeliveryVan van("VAN-1", "AA 1003-7", 1500.0, 90.0, 10.0);

    // Водитель категории B может водить фургон, но не тяжёлый грузовик/рефрижератор
    juniorDrv.assignVehicle(van, 2026);
    CHECK_EQUAL("VAN-1", juniorDrv.assignedVehicleId());
    CHECK_THROW(juniorDrv.assignVehicle(truck, 2026), DriverLicenseExpiredException);
    CHECK_THROW(juniorDrv.assignVehicle(reefer, 2026), DriverLicenseExpiredException);

    // Просроченные права и неисправный транспорт
    Driver expDrv("DRV-EXP", "Old License", 2000.0, 5, expired);
    CHECK_THROW(expDrv.assignVehicle(van, 2026), DriverLicenseExpiredException);

    truck.sendToMaintenance();
    CHECK_THROW(drv.assignVehicle(truck, 2026), MaintenanceRequiredException);
    truck.completeMaintenance();
    drv.assignVehicle(truck, 2026);
    CHECK_EQUAL("TRK-1", drv.assignedVehicleId());

    // Учёт часов вождения и сброс отдыха
    drv.logDrivingHours(4.5);
    drv.logDrivingHours(4.5);
    CHECK_CLOSE(9.0, drv.drivenHoursToday(), kEps);
    CHECK_THROW(drv.logDrivingHours(0.5), InvalidLogisticsDataException);
    CHECK_THROW(drv.logDrivingHours(0.0), InvalidLogisticsDataException);
    drv.restResetHours();
    CHECK_CLOSE(0.0, drv.drivenHoursToday(), kEps);

    // Обновление рейтинга безопасности: 0.8*4.8 + 0.2*3.8 = 4.6
    drv.updateSafetyRating(3.8);
    CHECK_CLOSE(4.6, drv.safetyRating(), kEps);
    CHECK_THROW(drv.updateSafetyRating(0.9), InvalidLogisticsDataException);
    CHECK_THROW(drv.updateSafetyRating(5.1), InvalidLogisticsDataException);

    CHECK_THROW(Driver("D", "N", 2000, 1, ceAdr, 0.0, 4.5), InvalidLogisticsDataException);
    CHECK_THROW(Driver("D", "N", 2000, 1, ceAdr, 25.0, 4.5), InvalidLogisticsDataException);
    CHECK_THROW(Driver("D", "N", 2000, 1, ceAdr, 9.0, 0.5), InvalidLogisticsDataException);
    CHECK_THROW(Driver("D", "N", 2000, 1, ceAdr, 9.0, 5.5), InvalidLogisticsDataException);
}

TEST(DispatcherLogisticianMechanicAndStaffPolymorphism) {
    DriverLicense ce("BY-CE-99", "CE", 2020, 2030, false, 0);
    Driver drv("DRV-S", "Pavel Orlov", 2400.0, 4, ce);
    Truck truck("TRK-S", "BB 2001-7", 10000.0, 600.0, 25.0);
    Route openRoute("RT-S1", makeMinskAddress(), makeWarsawAddress(), 500.0, 80.0, true);
    Route closedRoute("RT-S2", makeMinskAddress(), makeWarsawAddress(), 500.0, 80.0, false);
    TrafficMonitor tm("M1", 1.0, 80.0);

    // Dispatcher
    Dispatcher disp("DISP-01", "Olga Smirnova", 2200.0, 5, "East-EU");
    CHECK_EQUAL("East-EU", disp.shiftZone());
    CHECK_EQUAL(0, disp.managedRoutesCount());
    CHECK_EQUAL(0, disp.activeAlertsCount());

    CHECK_THROW(disp.assignRouteToDriver(drv, closedRoute, truck, 2026), RouteUnavailableException);
    disp.assignRouteToDriver(drv, openRoute, truck, 2026);
    disp.handleTrafficAlert(tm, 1.4, 11.0);
    CHECK_EQUAL(1, disp.managedRoutesCount());
    CHECK_EQUAL(1, disp.activeAlertsCount());
    CHECK(tm.incidentActive());
    // 2200 + 220 + 25 + 10 = 2455
    CHECK_CLOSE(2455.0, disp.calculateMonthlySalary(), kEps);
    CHECK_THROW(Dispatcher("D", "N", 2000.0, 1, ""), InvalidLogisticsDataException);

    // Logistician
    Logistician logi("LOG-01", "Elena Morozova", 3000.0, 5, "CILT-L4");
    CHECK_EQUAL("CILT-L4", logi.certificationCode());
    CHECK_EQUAL(0, logi.plannedShipmentsCount());
    CHECK_CLOSE(0.0, logi.costSavingsPercent(), kEps);

    Cargo c1("LC-1", "Machinery", CargoDimensions(100, 100, 100, 8000.0), 20000.0);
    Cargo tooHeavy("LC-2", "Heavy", CargoDimensions(100, 100, 100, 12000.0), 20000.0);
    CHECK_THROW(logi.optimizeCargoConsolidation(tooHeavy, truck), CargoOverloadException);
    // util = 80%, savings = min(20, 80*0.15) = 12%
    CHECK_CLOSE(80.0, logi.optimizeCargoConsolidation(c1, truck), kEps);
    CHECK_EQUAL(1, logi.plannedShipmentsCount());
    CHECK_CLOSE(12.0, logi.costSavingsPercent(), kEps);
    // Зарплата: 3000 + 300 + 3000*0.12(360) + 15 = 3675
    CHECK_CLOSE(3675.0, logi.calculateMonthlySalary(), kEps);

    // Оценка стоимости 1 км: fuel = (500/100)*25*2.0 = 250; toll(10000<=12000) = 80; (250+80)/500 = 0.66
    CHECK_CLOSE(0.66, logi.evaluateRouteCostEfficiency(openRoute, truck, 2.0), kEps);
    CHECK_THROW(logi.evaluateRouteCostEfficiency(openRoute, truck, 0.0), InvalidLogisticsDataException);
    CHECK_THROW(logi.evaluateRouteCostEfficiency(closedRoute, truck, 2.0), RouteUnavailableException);
    CHECK_THROW(Logistician("L", "N", 2000.0, 1, ""), InvalidLogisticsDataException);

    // Mechanic
    Mechanic mech("MECH-01", "Viktor Gromov", 2600.0, 5, "Diesel", 4);
    CHECK_EQUAL("Diesel", mech.specialization());
    CHECK_EQUAL(4, mech.certificationGrade());
    CHECK_EQUAL(0, mech.completedRepairsCount());
    CHECK(mech.inspectVehicle(truck, 15000.0));
    CHECK_THROW(mech.inspectVehicle(truck, 0.0), InvalidLogisticsDataException);

    truck.sendToMaintenance();
    CHECK(!mech.inspectVehicle(truck, 15000.0));
    // Ремонт: (40 + 4*10) * 3.5 = 280.0
    CHECK_CLOSE(280.0, mech.performRepair(truck, 3.5), kEps);
    CHECK(!truck.inMaintenance());
    CHECK_EQUAL(1, mech.completedRepairsCount());
    CHECK(mech.inspectVehicle(truck, 15000.0));
    // Зарплата: 2600 + 260 + 4*75(300) + 1*30 = 3190
    CHECK_CLOSE(3190.0, mech.calculateMonthlySalary(), kEps);

    CHECK_THROW(mech.performRepair(truck, 0.0), InvalidLogisticsDataException);
    CHECK_THROW(Mechanic("M", "N", 2000.0, 1, "", 3), InvalidLogisticsDataException);
    CHECK_THROW(Mechanic("M", "N", 2000.0, 1, "Spec", 0), InvalidLogisticsDataException);
    CHECK_THROW(Mechanic("M", "N", 2000.0, 1, "Spec", 7), InvalidLogisticsDataException);

    // Полиморфизм через Employee*
    std::vector<Employee*> team = {&drv, &disp, &logi, &mech};
    double totalTeamSalary = 0.0;
    for (const Employee* member : team) {
        totalTeamSalary += member->calculateMonthlySalary();
    }
    CHECK_CLOSE(drv.calculateMonthlySalary() + 2455.0 + 3675.0 + 3190.0, totalTeamSalary, kEps);
}

TEST(SparePartAndMaintenanceRecordWorkflow) {
    SparePart filter("SP-OIL-01", "Oil Filter", 45.0, 10, "HeavyTruck");
    CHECK_EQUAL("SP-OIL-01", filter.partNumber());
    CHECK_EQUAL("Oil Filter", filter.partName());
    CHECK_CLOSE(45.0, filter.unitCost(), kEps);
    CHECK_EQUAL(10, filter.stockQuantity());
    CHECK_EQUAL("HeavyTruck", filter.compatibleCategory());
    CHECK_CLOSE(450.0, filter.calculateTotalStockValue(), kEps);

    CHECK_CLOSE(90.0, filter.consumeStock(2), kEps);
    CHECK_EQUAL(8, filter.stockQuantity());
    filter.restock(4);
    CHECK_EQUAL(12, filter.stockQuantity());
    CHECK_THROW(filter.consumeStock(0), InvalidLogisticsDataException);
    CHECK_THROW(filter.consumeStock(20), InvalidLogisticsDataException);
    CHECK_THROW(filter.restock(0), InvalidLogisticsDataException);

    CHECK_THROW(SparePart("", "N", 10.0, 1), InvalidLogisticsDataException);
    CHECK_THROW(SparePart("P", "", 10.0, 1), InvalidLogisticsDataException);
    CHECK_THROW(SparePart("P", "N", 0.0, 1), InvalidLogisticsDataException);
    CHECK_THROW(SparePart("P", "N", 10.0, -1), InvalidLogisticsDataException);
    CHECK_THROW(SparePart("P", "N", 10.0, 1, ""), InvalidLogisticsDataException);

    // MaintenanceRecord
    Truck truck("TRK-MR", "MR 1010-7", 18000.0, 700.0, 28.0, 3, true, false, 15200.0);
    Truck otherTruck("TRK-OTHER", "MR 2020-7", 18000.0, 700.0, 28.0);
    Mechanic mech("MECH-MR", "Anton Belov", 2500.0, 3, "Engine", 5);

    MaintenanceRecord rec("MREC-01", "TRK-MR", "Scheduled 15k Service", 15200.0);
    CHECK_EQUAL("MREC-01", rec.recordId());
    CHECK_EQUAL("TRK-MR", rec.vehicleId());
    CHECK_EQUAL("Scheduled 15k Service", rec.serviceType());
    CHECK_CLOSE(15200.0, rec.odometerAtServiceKm(), kEps);
    CHECK_CLOSE(0.0, rec.laborCost(), kEps);
    CHECK_CLOSE(0.0, rec.partsCost(), kEps);
    CHECK(!rec.isCompleted());

    rec.addSparePartUsage(filter, 2); // 2 * 45 = 90
    CHECK_CLOSE(90.0, rec.partsCost(), kEps);

    // Несоответствие ID транспорта
    CHECK_THROW(rec.executeService(mech, otherTruck, 2.0), InvalidLogisticsDataException);

    // Успешное выполнение ТО: labor = (40 + 5*10)*2.0 = 180, parts = 90 -> 270
    CHECK_CLOSE(270.0, rec.executeService(mech, truck, 2.0), kEps);
    CHECK(rec.isCompleted());
    CHECK_CLOSE(180.0, rec.laborCost(), kEps);
    CHECK_CLOSE(270.0, rec.totalServiceCost(), kEps);
    CHECK(!truck.isMaintenanceDue(15000.0));

    // Повторное добавление запчастей или выполнение завершённого ТО запрещено
    CHECK_THROW(rec.addSparePartUsage(filter, 1), InvalidLogisticsDataException);
    CHECK_THROW(rec.executeService(mech, truck, 1.0), InvalidLogisticsDataException);

    CHECK_THROW(MaintenanceRecord("", "V", "T", 0.0), InvalidLogisticsDataException);
    CHECK_THROW(MaintenanceRecord("R", "", "T", 0.0), InvalidLogisticsDataException);
    CHECK_THROW(MaintenanceRecord("R", "V", "", 0.0), InvalidLogisticsDataException);
    CHECK_THROW(MaintenanceRecord("R", "V", "T", -10.0), InvalidLogisticsDataException);
}

} // SUITE(StaffAndMaintenanceSuite)

// ============================================================================
// SUITE 7: Клиенты, лояльность, заказы, расписание и трекинг (CustomersAndOrders)
// ============================================================================
SUITE(CustomersAndOrdersSuite) {

TEST(LoyaltyProgramTiersDiscountsAndRedemption) {
    LoyaltyProgram lp("LOYAL-CORP", 0);
    CHECK_EQUAL("LOYAL-CORP", lp.programCode());
    CHECK_EQUAL("Bronze", lp.tierName());
    CHECK_EQUAL(0, lp.points());
    CHECK_CLOSE(0.0, lp.discountPercent(), kEps);
    CHECK_EQUAL(0, lp.totalOrdersCount());

    // 6000 -> 600 баллов -> Silver (5%)
    lp.awardPoints(6000.0);
    CHECK_EQUAL("Silver", lp.tierName());
    CHECK_EQUAL(600, lp.points());
    CHECK_CLOSE(5.0, lp.discountPercent(), kEps);
    CHECK_EQUAL(1, lp.totalOrdersCount());
    CHECK_CLOSE(950.0, lp.calculateDiscountedPrice(1000.0), kEps);

    // +15000 -> +1500 баллов (2100) -> Gold (10%)
    lp.awardPoints(15000.0);
    CHECK_EQUAL("Gold", lp.tierName());
    CHECK_CLOSE(10.0, lp.discountPercent(), kEps);
    CHECK_CLOSE(900.0, lp.calculateDiscountedPrice(1000.0), kEps);

    // +30000 -> +3000 баллов (5100) -> Platinum (15%)
    lp.awardPoints(30000.0);
    CHECK_EQUAL("Platinum", lp.tierName());
    CHECK_CLOSE(15.0, lp.discountPercent(), kEps);
    CHECK_CLOSE(850.0, lp.calculateDiscountedPrice(1000.0), kEps);

    // Списание баллов с понижением уровня обратно в Gold
    CHECK_CLOSE(100.0, lp.redeemPoints(200), kEps); // 5100 - 200 = 4900
    CHECK_EQUAL(4900, lp.points());
    CHECK_EQUAL("Gold", lp.recalculateTier());

    CHECK_THROW(lp.awardPoints(0.0), InvalidLogisticsDataException);
    CHECK_THROW(lp.calculateDiscountedPrice(-10.0), InvalidLogisticsDataException);
    CHECK_THROW(lp.redeemPoints(0), InvalidLogisticsDataException);
    CHECK_THROW(lp.redeemPoints(5000), InvalidLogisticsDataException);
    CHECK_THROW(LoyaltyProgram("", 0), InvalidLogisticsDataException);
    CHECK_THROW(LoyaltyProgram("L", -1), InvalidLogisticsDataException);
}

TEST(CustomerCreditLimitPaymentsAndLoyalty) {
    LoyaltyProgram silver("LOYAL-S", 500);
    Customer cust("CUST-01", "BelTech LLC", "ops@beltech.by", makeMinskAddress(), 10000.0, silver);

    CHECK_EQUAL("CUST-01", cust.customerId());
    CHECK_EQUAL("BelTech LLC", cust.companyName());
    CHECK_EQUAL("ops@beltech.by", cust.contactEmail());
    CHECK_EQUAL("Minsk", cust.address().city());
    CHECK_CLOSE(10000.0, cust.creditLimit(), kEps);
    CHECK_CLOSE(0.0, cust.balanceDue(), kEps);
    CHECK_EQUAL("Silver", cust.loyalty().tierName());

    CHECK(cust.canAffordOrder(10000.0));
    CHECK(!cust.canAffordOrder(10000.01));
    CHECK_THROW(cust.canAffordOrder(-1.0), InvalidLogisticsDataException);

    // Применение лояльности Silver (5% скидка от 4000 = 3800, +380 баллов -> 880)
    CHECK_CLOSE(3800.0, cust.applyLoyaltyForOrder(4000.0), kEps);
    CHECK_EQUAL(880, cust.loyalty().points());
    CHECK_THROW(cust.applyLoyaltyForOrder(0.0), InvalidLogisticsDataException);

    cust.chargeAccount(6000.0);
    CHECK_CLOSE(6000.0, cust.balanceDue(), kEps);
    CHECK_THROW(cust.chargeAccount(5000.0), InsufficientBudgetException);
    CHECK_THROW(cust.chargeAccount(0.0), InvalidLogisticsDataException);

    cust.recordPayment(2500.0);
    CHECK_CLOSE(3500.0, cust.balanceDue(), kEps);
    cust.recordPayment(3500.0);
    CHECK_CLOSE(0.0, cust.balanceDue(), kEps);
    CHECK_THROW(cust.recordPayment(0.0), InvalidLogisticsDataException);
    CHECK_THROW(cust.recordPayment(10.0), InvalidLogisticsDataException);

    CHECK_THROW(Customer("", "Co", "a@b.com", makeMinskAddress()), InvalidLogisticsDataException);
    CHECK_THROW(Customer("C", "", "a@b.com", makeMinskAddress()), InvalidLogisticsDataException);
    CHECK_THROW(Customer("C", "Co", "invalid-email", makeMinskAddress()),
                InvalidLogisticsDataException);
    CHECK_THROW(Customer("C", "Co", "a@b.com", makeMinskAddress(), 0.0),
                InvalidLogisticsDataException);
}

TEST(ShipmentOrderTransitionsAndCostEstimation) {
    Address minsk = makeMinskAddress();
    Address warsaw = makeWarsawAddress();
    ShipmentOrder order("ORD-01", "CUST-01", "CRG-01", minsk, warsaw, 2500.0);

    CHECK_EQUAL("ORD-01", order.orderId());
    CHECK_EQUAL("CUST-01", order.customerId());
    CHECK_EQUAL("CRG-01", order.cargoId());
    CHECK_EQUAL("Minsk", order.origin().city());
    CHECK_EQUAL("Warsaw", order.destination().city());
    CHECK_EQUAL("CREATED", order.status());
    CHECK_CLOSE(2500.0, order.quotedPrice(), kEps);
    CHECK_EQUAL("", order.assignedVehicleId());
    CHECK_EQUAL("", order.assignedDriverId());

    Truck truck("TRK-O1", "OO 1111-7", 20000.0, 800.0, 30.0);
    truck.sendToMaintenance();
    CHECK_THROW(order.assignResources(truck, "DRV-1"), MaintenanceRequiredException);
    truck.completeMaintenance();
    CHECK_THROW(order.assignResources(truck, ""), InvalidLogisticsDataException);

    // Недопустимый прямой переход CREATED -> DELIVERED
    CHECK_THROW(order.transitionStatus("DELIVERED"), OrderStatusException);

    order.assignResources(truck, "DRV-1");
    CHECK_EQUAL("ASSIGNED", order.status());
    CHECK_EQUAL("TRK-O1", order.assignedVehicleId());
    CHECK_EQUAL("DRV-1", order.assignedDriverId());
    CHECK_THROW(order.assignResources(truck, "DRV-2"), OrderStatusException);

    order.transitionStatus("IN_TRANSIT");
    CHECK_EQUAL("IN_TRANSIT", order.status());
    // В пути отменить заказ нельзя
    CHECK_THROW(order.cancelOrder(), OrderStatusException);

    order.transitionStatus("DELIVERED");
    CHECK_EQUAL("DELIVERED", order.status());
    CHECK_THROW(order.transitionStatus("CANCELLED"), OrderStatusException);

    // Отмена из CREATED и из ASSIGNED
    ShipmentOrder c1("ORD-C1", "CUST-1", "CRG-1", minsk, warsaw, 1000.0);
    c1.cancelOrder();
    CHECK_EQUAL("CANCELLED", c1.status());
    ShipmentOrder c2("ORD-C2", "CUST-1", "CRG-1", minsk, warsaw, 1000.0);
    c2.transitionStatus("ASSIGNED");
    c2.cancelOrder();
    CHECK_EQUAL("CANCELLED", c2.status());

    // Оценка стоимости с обычным и опасным грузом (ветка dynamic_cast<HazardousCargo*>)
    Route route("RT-EST", minsk, warsaw, 500.0, 100.0, true);
    Cargo plain("C-P", "Goods", CargoDimensions(100, 100, 100, 1000.0), 5000.0);
    HazardousCargo haz("C-H", "Solvent", CargoDimensions(100, 100, 100, 1000.0),
                       5000.0, 3, "UN1203", true, true);

    const double expectedPlain = 500.0 * 2.0 + plain.calculateHandlingFee() + 100.0;
    CHECK_CLOSE(expectedPlain, order.calculateEstimatedCost(plain, route, 2.0), kEps);

    const double expectedHaz = 500.0 * 2.0 + haz.calculateHandlingFee() + 100.0 +
                               haz.calculateHazardSurcharge(500.0);
    CHECK_CLOSE(expectedHaz, order.calculateEstimatedCost(haz, route, 2.0), kEps);

    CHECK_THROW(order.calculateEstimatedCost(plain, route, 0.0), InvalidLogisticsDataException);
    route.closeRoute();
    CHECK_THROW(order.calculateEstimatedCost(plain, route, 2.0), RouteUnavailableException);

    CHECK_THROW(ShipmentOrder("", "C", "G", minsk, warsaw, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(ShipmentOrder("O", "", "G", minsk, warsaw, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(ShipmentOrder("O", "C", "", minsk, warsaw, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(ShipmentOrder("O", "C", "G", minsk, warsaw, 0.0), InvalidLogisticsDataException);
}

TEST(DeliveryScheduleCapacityLookupAndStatusCounts) {
    DeliverySchedule sched("SCHED-DAY1", 2, "2026-05-20");
    CHECK_EQUAL("SCHED-DAY1", sched.scheduleId());
    CHECK_EQUAL(2, sched.maxDailyOrders());
    CHECK_EQUAL("2026-05-20", sched.operatingDate());
    CHECK_EQUAL(std::size_t{0}, sched.activeOrders().size());

    ShipmentOrder o1("ORD-1", "C1", "G1", makeMinskAddress(), makeBrestAddress(), 500.0);
    ShipmentOrder o2("ORD-2", "C2", "G2", makeMinskAddress(), makeWarsawAddress(), 1200.0);
    ShipmentOrder o3("ORD-3", "C3", "G3", makeMinskAddress(), makeBerlinAddress(), 2500.0);

    sched.scheduleOrder(o1);
    sched.scheduleOrder(o2);
    CHECK_EQUAL(std::size_t{2}, sched.activeOrders().size());
    CHECK_THROW(sched.scheduleOrder(o3), OrderStatusException);

    // Поиск по ID (non-const и const перегрузки!)
    ShipmentOrder& foundMut = sched.findOrderById("ORD-1");
    CHECK_EQUAL("ORD-1", foundMut.orderId());
    CHECK_THROW(sched.findOrderById("ORD-NONE"), OrderStatusException);

    const DeliverySchedule& constSched = sched;
    const ShipmentOrder& foundConst = constSched.findOrderById("ORD-2");
    CHECK_EQUAL("ORD-2", foundConst.orderId());
    CHECK_THROW(constSched.findOrderById("ORD-NONE"), OrderStatusException);

    sched.updateOrderStatus("ORD-1", "ASSIGNED");
    CHECK_EQUAL(1, sched.countOrdersByStatus("ASSIGNED"));
    CHECK_EQUAL(1, sched.countOrdersByStatus("CREATED"));
    CHECK_EQUAL(0, sched.countOrdersByStatus("DELIVERED"));

    CHECK_THROW(DeliverySchedule("", 10, "2026-05-20"), InvalidLogisticsDataException);
    CHECK_THROW(DeliverySchedule("S", 0, "2026-05-20"), InvalidLogisticsDataException);
    CHECK_THROW(DeliverySchedule("S", 10, ""), InvalidLogisticsDataException);
}

TEST(TrackingEventAndShipmentTrackerTimelineAndGPS) {
    Address minsk = makeMinskAddress();
    Address brest = makeBrestAddress();
    Address warsaw = makeWarsawAddress();

    TrackingEvent e1("EV-1", "ORD-10", "Minsk Depot", 1.0, "Departed hub", minsk.coordinates());
    TrackingEvent e2("EV-2", "ORD-10", "Brest Border", 6.5, "Border DELAY at customs", brest.coordinates());
    TrackingEvent e3("EV-3", "ORD-10", "Warsaw Terminal", 10.25, "Package DELIVERED to recipient",
                     warsaw.coordinates());
    TrackingEvent eOther("EV-4", "ORD-99", "Berlin", 3.0, "In transit", makeBerlinAddress().coordinates());

    CHECK_EQUAL("EV-2", e2.eventId());
    CHECK_EQUAL("ORD-10", e2.orderId());
    CHECK_EQUAL("Brest Border", e2.locationName());
    CHECK_CLOSE(6.5, e2.timestampHour(), kEps);
    CHECK_EQUAL("Border DELAY at customs", e2.statusNote());
    CHECK_CLOSE(brest.coordinates().latitude(), e2.position().latitude(), kEps);
    CHECK(e2.isDelayEvent());
    CHECK(!e1.isDelayEvent());
    CHECK(e2.distanceFromOriginKm(minsk.coordinates()) > 250.0);
    CHECK(containsText(e1.formatEventLog(), "[EV-1 | Order ORD-10 | t=1.00h] Minsk Depot: Departed hub"));

    // Проверка сортировки хронологии (добавляем события не по порядку)
    ShipmentTracker tracker("TRK-SYS-1", "");
    CHECK_EQUAL("TRK-SYS-1", tracker.trackerSystemId());
    CHECK_EQUAL("", tracker.activeOrderId());
    CHECK_CLOSE(0.0, tracker.lastKnownProgressPercent(), kEps);

    tracker.recordEvent(e3); // activeOrderId_ автоматически станет "ORD-10"
    tracker.recordEvent(eOther);
    tracker.recordEvent(e1);
    tracker.recordEvent(e2);

    CHECK_EQUAL("ORD-10", tracker.activeOrderId());
    CHECK_EQUAL(std::size_t{4}, tracker.events().size());

    std::vector<TrackingEvent> timeline = tracker.getOrderTimeline("ORD-10");
    CHECK_EQUAL(std::size_t{3}, timeline.size());
    CHECK_EQUAL("EV-1", timeline[0].eventId());
    CHECK_EQUAL("EV-2", timeline[1].eventId());
    CHECK_EQUAL("EV-3", timeline[2].eventId());

    CHECK(tracker.hasDeliveryCompleted("ORD-10"));
    CHECK(!tracker.hasDeliveryCompleted("ORD-99"));

    // Обновление прогресса по GPS
    Route route("RT-MW", minsk, warsaw, 500.0, 50.0);
    GPSTracker gps("GPS-T1", brest.coordinates(), 80.0);
    double progress = tracker.updateProgressFromGPS(gps, route);
    CHECK(progress > 0.0 && progress < 100.0);
    CHECK_CLOSE(progress, tracker.lastKnownProgressPercent(), kEps);

    // Прибытие в пункт назначения -> 100%
    gps.updateTelemetry(warsaw.coordinates(), 0.0);
    CHECK_CLOSE(100.0, tracker.updateProgressFromGPS(gps, route), kEps);

    // Неактивный GPS -> исключение
    gps.consumeBattery(40.0); // батарея = 0
    CHECK_THROW(tracker.updateProgressFromGPS(gps, route), InvalidLogisticsDataException);

    CHECK_THROW(TrackingEvent("", "O", "L", 1.0, "N"), InvalidLogisticsDataException);
    CHECK_THROW(TrackingEvent("E", "", "L", 1.0, "N"), InvalidLogisticsDataException);
    CHECK_THROW(TrackingEvent("E", "O", "", 1.0, "N"), InvalidLogisticsDataException);
    CHECK_THROW(TrackingEvent("E", "O", "L", -1.0, "N"), InvalidLogisticsDataException);
    CHECK_THROW(TrackingEvent("E", "O", "L", 1.0, ""), InvalidLogisticsDataException);
    CHECK_THROW(ShipmentTracker(""), InvalidLogisticsDataException);
}

} // SUITE(CustomersAndOrdersSuite)

// ============================================================================
// SUITE 8: Коммуникации, отзывы и претензии (CustomerServiceAndComms)
// ============================================================================
SUITE(CustomerServiceAndCommsSuite) {

TEST(NotificationAndNotificationService) {
    Notification ntf("NTF-1", "CUST-1", "Email", "Order created", 4);
    CHECK_EQUAL("NTF-1", ntf.notificationId());
    CHECK_EQUAL("CUST-1", ntf.recipientId());
    CHECK_EQUAL("Email", ntf.channel());
    CHECK_EQUAL("Order created", ntf.message());
    CHECK_EQUAL(4, ntf.priority());
    CHECK(!ntf.isSent());
    CHECK(containsText(ntf.formatSummary(), "[PENDING]"));

    ntf.escalatePriority();
    CHECK_EQUAL(5, ntf.priority());
    ntf.escalatePriority(); // потолок приоритета 5
    CHECK_EQUAL(5, ntf.priority());

    ntf.dispatchNotification();
    CHECK(ntf.isSent());
    CHECK(containsText(ntf.formatSummary(), "[SENT]"));
    CHECK_THROW(ntf.dispatchNotification(), InvalidLogisticsDataException);

    CHECK_THROW(Notification("", "R", "SMS", "M"), InvalidLogisticsDataException);
    CHECK_THROW(Notification("N", "", "SMS", "M"), InvalidLogisticsDataException);
    CHECK_THROW(Notification("N", "R", "", "M"), InvalidLogisticsDataException);
    CHECK_THROW(Notification("N", "R", "SMS", ""), InvalidLogisticsDataException);
    CHECK_THROW(Notification("N", "R", "SMS", "M", 0), InvalidLogisticsDataException);
    CHECK_THROW(Notification("N", "R", "SMS", "M", 6), InvalidLogisticsDataException);

    // NotificationService (SMS и Email режимы)
    ShipmentOrder order("ORD-N1", "CUST-7", "CRG-7", makeMinskAddress(), makeBrestAddress(), 400.0);
    NotificationService smsSvc("SmsNotifier", true);
    CHECK_EQUAL("SmsNotifier", smsSvc.serviceName());
    CHECK(smsSvc.smsEnabled());
    CHECK_EQUAL(0, smsSvc.sentCount());

    smsSvc.enqueueOrderAlert(order, "Dispatched", 3);
    smsSvc.enqueueOrderAlert(order, "Arrived", 2);
    CHECK_EQUAL(std::size_t{2}, smsSvc.queue().size());
    CHECK_EQUAL("SMS", smsSvc.queue()[0].channel());
    CHECK_EQUAL(2, smsSvc.countPendingNotifications());

    CHECK_EQUAL(2, smsSvc.processQueue());
    CHECK_EQUAL(2, smsSvc.sentCount());
    CHECK_EQUAL(0, smsSvc.countPendingNotifications());
    CHECK_EQUAL(0, smsSvc.processQueue());

    NotificationService emailSvc("EmailNotifier", false);
    emailSvc.enqueueOrderAlert(order, "Invoice ready", 1);
    CHECK_EQUAL("Email", emailSvc.queue()[0].channel());
    CHECK_THROW(NotificationService(""), InvalidLogisticsDataException);
}

TEST(CustomerFeedbackDamageClaimAndSupportDesk) {
    CustomerFeedback pos("FB-1", "C1", "O1", 5, "Fast delivery!");
    CustomerFeedback neg("FB-2", "C2", "O2", 2, "Box dented");

    CHECK_EQUAL("FB-1", pos.feedbackId());
    CHECK_EQUAL("C1", pos.customerId());
    CHECK_EQUAL("O1", pos.orderId());
    CHECK_EQUAL(5, pos.rating());
    CHECK_EQUAL("Fast delivery!", pos.comment());
    CHECK(!pos.isResolved());
    CHECK(pos.isPositive());
    CHECK(!neg.isPositive());
    CHECK_CLOSE(40.0, pos.calculateSatisfactionImpact(), kEps);
    CHECK_CLOSE(-20.0, neg.calculateSatisfactionImpact(), kEps);

    CHECK_THROW(CustomerFeedback("", "C", "O", 5, ""), InvalidLogisticsDataException);
    CHECK_THROW(CustomerFeedback("F", "", "O", 5, ""), InvalidLogisticsDataException);
    CHECK_THROW(CustomerFeedback("F", "C", "", 5, ""), InvalidLogisticsDataException);
    CHECK_THROW(CustomerFeedback("F", "C", "O", 0, ""), InvalidLogisticsDataException);
    CHECK_THROW(CustomerFeedback("F", "C", "O", 6, ""), InvalidLogisticsDataException);

    // DamageClaim: оценка, одобрение, отклонение и ошибки финализированной претензии
    Cargo cargo("CRG-CLM", "TV Sets", CargoDimensions(120, 80, 80, 150.0), 10000.0);
    Cargo otherCargo("CRG-DIFF", "Other", CargoDimensions(50, 50, 50, 50.0), 1000.0);

    DamageClaim claim1("CLM-1", "ORD-1", "CRG-CLM", 3000.0);
    CHECK_EQUAL("CLM-1", claim1.claimId());
    CHECK_EQUAL("ORD-1", claim1.orderId());
    CHECK_EQUAL("CRG-CLM", claim1.cargoId());
    CHECK_CLOSE(3000.0, claim1.claimedAmount(), kEps);
    CHECK_CLOSE(0.0, claim1.approvedAmount(), kEps);
    CHECK_EQUAL("OPEN", claim1.status());

    CHECK_THROW(claim1.evaluateClaim(cargo, 0.0), InvalidLogisticsDataException);
    CHECK_THROW(claim1.evaluateClaim(cargo, 1.1), InvalidLogisticsDataException);
    CHECK_THROW(claim1.evaluateClaim(otherCargo, 0.5), InvalidLogisticsDataException);

    // min(3000, 10000 * 0.25) = 2500
    CHECK_CLOSE(2500.0, claim1.evaluateClaim(cargo, 0.25), kEps);
    CHECK_EQUAL("UNDER_REVIEW", claim1.status());
    CHECK_THROW(claim1.approveClaim(-1.0), InvalidLogisticsDataException);
    CHECK_THROW(claim1.approveClaim(3500.0), InvalidLogisticsDataException);

    claim1.approveClaim(2500.0);
    CHECK_EQUAL("APPROVED", claim1.status());
    CHECK_CLOSE(2500.0, claim1.approvedAmount(), kEps);
    CHECK_THROW(claim1.evaluateClaim(cargo, 0.5), InvalidLogisticsDataException);
    CHECK_THROW(claim1.approveClaim(1000.0), InvalidLogisticsDataException);
    CHECK_THROW(claim1.rejectClaim(), InvalidLogisticsDataException);

    DamageClaim claim2("CLM-2", "ORD-2", "CRG-CLM", 5000.0);
    claim2.rejectClaim();
    CHECK_EQUAL("REJECTED", claim2.status());
    CHECK_CLOSE(0.0, claim2.approvedAmount(), kEps);
    CHECK_THROW(claim2.rejectClaim(), InvalidLogisticsDataException);

    CHECK_THROW(DamageClaim("", "O", "C", 100.0), InvalidLogisticsDataException);
    CHECK_THROW(DamageClaim("D", "", "C", 100.0), InvalidLogisticsDataException);
    CHECK_THROW(DamageClaim("D", "O", "", 100.0), InvalidLogisticsDataException);
    CHECK_THROW(DamageClaim("D", "O", "C", 0.0), InvalidLogisticsDataException);

    // CustomerSupportDesk
    CustomerSupportDesk desk("Support-24/7");
    CHECK_EQUAL("Support-24/7", desk.deskName());
    CHECK_CLOSE(0.0, desk.calculateAverageRating(), kEps);
    CHECK_EQUAL(0, desk.openTicketsCount());

    desk.submitFeedback(pos);
    neg.markResolved();
    CHECK(neg.isResolved());
    desk.submitFeedback(neg); // уже resolved -> openTicketsCount остаётся 1
    CHECK_EQUAL(std::size_t{2}, desk.feedbacks().size());
    CHECK_EQUAL(1, desk.openTicketsCount());
    CHECK_CLOSE(3.5, desk.calculateAverageRating(), kEps);

    DamageClaim deskClaim("CLM-DESK", "ORD-1", "CRG-CLM", 4000.0);
    CHECK_CLOSE(4000.0, desk.fileDamageClaim(deskClaim, cargo, 0.5), kEps); // min(4000, 5000)
    CHECK_EQUAL(std::size_t{1}, desk.claims().size());
    CHECK_EQUAL(2, desk.openTicketsCount());

    CHECK_EQUAL(1, desk.resolveAllFeedbacks());
    CHECK_EQUAL(1, desk.openTicketsCount()); // 1 претензия остаётся открытой
    CHECK_EQUAL(0, desk.resolveAllFeedbacks());

    CHECK_THROW(CustomerSupportDesk(""), InvalidLogisticsDataException);
}

} // SUITE(CustomerServiceAndCommsSuite)

// ============================================================================
// SUITE 9: Страхование, счета, платежи, налоги, зарплаты и финансы
// ============================================================================
SUITE(FinanceAndInsuranceSuite) {

TEST(InsurancePolicyValidationPayoutAndRenewal) {
    InsurancePolicy pol("POL-2026-01", "CRG-1", 50000.0, 1200.0, 2026, true);
    CHECK_EQUAL("POL-2026-01", pol.policyNumber());
    CHECK_EQUAL("CRG-1", pol.insuredEntityId());
    CHECK_CLOSE(50000.0, pol.coverageLimit(), kEps);
    CHECK_CLOSE(1200.0, pol.premiumAmount(), kEps);
    CHECK_EQUAL(2026, pol.expiryYear());
    CHECK(pol.isActive());

    pol.validateActiveInYear(2026);
    CHECK_CLOSE(12000.0, pol.calculateClaimPayout(12000.0, 2026), kEps);
    CHECK_CLOSE(50000.0, pol.calculateClaimPayout(80000.0, 2026), kEps); // ограничение лимитом
    CHECK_THROW(pol.calculateClaimPayout(-5.0, 2026), InvalidLogisticsDataException);
    CHECK_THROW(pol.validateActiveInYear(2027), InsuranceExpiredException);
    CHECK_THROW(pol.calculateClaimPayout(1000.0, 2027), InsuranceExpiredException);

    // Продление полиса (в т.ч. неактивного)
    InsurancePolicy inactivePol("POL-OFF", "CRG-2", 20000.0, 500.0, 2025, false);
    CHECK_THROW(inactivePol.validateActiveInYear(2025), InsuranceExpiredException);
    CHECK_THROW(inactivePol.renewPolicy(2025, 600.0), InvalidLogisticsDataException);
    CHECK_THROW(inactivePol.renewPolicy(2027, -10.0), InvalidLogisticsDataException);
    inactivePol.renewPolicy(2028, 650.0);
    CHECK(inactivePol.isActive());
    CHECK_EQUAL(2028, inactivePol.expiryYear());
    CHECK_CLOSE(650.0, inactivePol.premiumAmount(), kEps);
    inactivePol.validateActiveInYear(2028);

    CHECK_THROW(InsurancePolicy("", "E", 1000, 50, 2026), InvalidLogisticsDataException);
    CHECK_THROW(InsurancePolicy("P", "", 1000, 50, 2026), InvalidLogisticsDataException);
    CHECK_THROW(InsurancePolicy("P", "E", 0, 50, 2026), InvalidLogisticsDataException);
    CHECK_THROW(InsurancePolicy("P", "E", 1000, -1, 2026), InvalidLogisticsDataException);
    CHECK_THROW(InsurancePolicy("P", "E", 1000, 50, 1999), InvalidLogisticsDataException);
}

TEST(InvoicePaymentAndFinanceAccount) {
    Invoice inv("INV-01", "ORD-01", "CUST-01", 10000.0, 2000.0);
    CHECK_EQUAL("INV-01", inv.invoiceNumber());
    CHECK_EQUAL("ORD-01", inv.orderId());
    CHECK_EQUAL("CUST-01", inv.customerId());
    CHECK_CLOSE(10000.0, inv.subtotal(), kEps);
    CHECK_CLOSE(2000.0, inv.taxAmount(), kEps);
    CHECK(!inv.isPaid());
    CHECK_CLOSE(12000.0, inv.calculateTotalDue(), kEps);

    // Начисление пени +5% к subtotal -> 10500 + 2000 = 12500
    inv.applyLateFee(5.0);
    CHECK_CLOSE(10500.0, inv.subtotal(), kEps);
    CHECK_CLOSE(12500.0, inv.calculateTotalDue(), kEps);
    CHECK_THROW(inv.applyLateFee(0.0), InvalidLogisticsDataException);

    Customer cust("CUST-01", "Acme", "bill@acme.by", makeMinskAddress(), 20000.0);
    cust.chargeAccount(12500.0);

    // Недостаточная сумма платежа -> InsufficientBudgetException
    Payment shortPay("PAY-SHORT", "INV-01", 10000.0, "Card");
    CHECK(shortPay.isHighValuePayment());
    CHECK(containsText(shortPay.generateReceipt(), "PENDING"));
    CHECK_THROW(shortPay.processPayment(inv, cust), InsufficientBudgetException);

    // Несовпадение номера счёта
    Payment wrongInvPay("PAY-BAD", "INV-999", 12500.0, "Wire");
    CHECK_THROW(wrongInvPay.processPayment(inv, cust), InvalidLogisticsDataException);

    // Успешный платёж через FinanceAccount
    FinanceAccount account("BY88TEST0001", 100000.0, 20000.0);
    CHECK_EQUAL("BY88TEST0001", account.accountNumber());
    CHECK_CLOSE(100000.0, account.companyBalance(), kEps);
    CHECK_CLOSE(20000.0, account.reserveMinimum(), kEps);
    CHECK_CLOSE(5.0, account.calculateReserveRatio(), kEps);

    Payment fullPay("PAY-01", "INV-01", 12500.0, "BankTransfer");
    CHECK_EQUAL("PAY-01", fullPay.paymentId());
    CHECK_EQUAL("INV-01", fullPay.invoiceNumber());
    CHECK_CLOSE(12500.0, fullPay.amount(), kEps);
    CHECK_EQUAL("BankTransfer", fullPay.method());
    CHECK(!fullPay.isConfirmed());

    account.collectInvoicePayment(inv, cust, fullPay);
    CHECK(inv.isPaid());
    CHECK(fullPay.isConfirmed());
    CHECK_CLOSE(0.0, cust.balanceDue(), kEps);
    CHECK_CLOSE(112500.0, account.companyBalance(), kEps);
    CHECK_CLOSE(12500.0, account.totalRevenue(), kEps);
    CHECK(containsText(fullPay.generateReceipt(), "CONFIRMED"));

    // Повторная оплата / пеня на оплаченный счёт
    CHECK_THROW(inv.markPaid(), InvalidLogisticsDataException);
    CHECK_THROW(inv.applyLateFee(5.0), InvalidLogisticsDataException);
    CHECK_THROW(fullPay.processPayment(inv, cust), InvalidLogisticsDataException);
    Payment dupPay("PAY-DUP", "INV-01", 12500.0);
    CHECK_THROW(dupPay.processPayment(inv, cust), InvalidLogisticsDataException);

    // Малый платёж (не high-value) и списание/резерв на счёте
    Payment smallPay("PAY-SM", "INV-02", 500.0);
    CHECK(!smallPay.isHighValuePayment());

    account.withdrawExpense(90000.0); // 112500 - 90000 = 22500 >= 20000
    CHECK_CLOSE(22500.0, account.companyBalance(), kEps);
    CHECK_CLOSE(90000.0, account.totalExpenses(), kEps);
    CHECK_THROW(account.withdrawExpense(3000.0), InsufficientBudgetException); // ниже резерва 20000
    CHECK_THROW(account.depositRevenue(0.0), InvalidLogisticsDataException);
    CHECK_THROW(account.withdrawExpense(0.0), InvalidLogisticsDataException);

    // Нулевой резервный минимум -> calculateReserveRatio возвращает 1.0
    FinanceAccount noReserve("BY00ZERO", 5000.0, 0.0);
    CHECK_CLOSE(1.0, noReserve.calculateReserveRatio(), kEps);

    // Валидация конструкторов
    CHECK_THROW(Invoice("", "O", "C", 100, 20), InvalidLogisticsDataException);
    CHECK_THROW(Invoice("I", "", "C", 100, 20), InvalidLogisticsDataException);
    CHECK_THROW(Invoice("I", "O", "", 100, 20), InvalidLogisticsDataException);
    CHECK_THROW(Invoice("I", "O", "C", -1, 20), InvalidLogisticsDataException);
    CHECK_THROW(Invoice("I", "O", "C", 100, -1), InvalidLogisticsDataException);
    CHECK_THROW(Payment("", "I", 100), InvalidLogisticsDataException);
    CHECK_THROW(Payment("P", "", 100), InvalidLogisticsDataException);
    CHECK_THROW(Payment("P", "I", 0), InvalidLogisticsDataException);
    CHECK_THROW(Payment("P", "I", 100, ""), InvalidLogisticsDataException);
    CHECK_THROW(FinanceAccount("", 100, 10), InvalidLogisticsDataException);
    CHECK_THROW(FinanceAccount("A", -1, 10), InvalidLogisticsDataException);
    CHECK_THROW(FinanceAccount("A", 100, -1), InvalidLogisticsDataException);
}

TEST(TaxCalculatorPayrollManagerAndProfitAnalyzer) {
    TaxCalculator tax("BY", 20.0, 18.0, 1.05);
    CHECK_EQUAL("BY", tax.jurisdiction());
    CHECK_CLOSE(20.0, tax.vatRatePercent(), kEps);
    CHECK_CLOSE(18.0, tax.corporateTaxRatePercent(), kEps);
    CHECK_CLOSE(1.05, tax.customsDutyFactor(), kEps);

    CHECK_CLOSE(2000.0, tax.calculateVat(10000.0), kEps);
    CHECK_CLOSE(900.0, tax.calculateCorporateTax(5000.0), kEps);
    CHECK_CLOSE(0.0, tax.calculateCorporateTax(-2000.0), kEps);
    CHECK_CLOSE(2900.0, tax.calculateTotalTaxBurden(10000.0, 5000.0), kEps);
    CHECK_THROW(tax.calculateVat(-1.0), InvalidLogisticsDataException);
    CHECK_THROW(tax.calculateTotalTaxBurden(-1.0, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(TaxCalculator("", 20, 18, 1.0), InvalidLogisticsDataException);
    CHECK_THROW(TaxCalculator("BY", -1, 18, 1.0), InvalidLogisticsDataException);
    CHECK_THROW(TaxCalculator("BY", 101, 18, 1.0), InvalidLogisticsDataException);
    CHECK_THROW(TaxCalculator("BY", 20, -1, 1.0), InvalidLogisticsDataException);
    CHECK_THROW(TaxCalculator("BY", 20, 101, 1.0), InvalidLogisticsDataException);
    CHECK_THROW(TaxCalculator("BY", 20, 18, 0.0), InvalidLogisticsDataException);

    // PayrollManager
    PayrollManager pm("HR-01", 10.0, 13.0);
    CHECK_EQUAL("HR-01", pm.departmentCode());
    CHECK_CLOSE(0.0, pm.totalPaidYtd(), kEps);
    CHECK_CLOSE(10.0, pm.bonusPoolPercent(), kEps);
    CHECK_CLOSE(13.0, pm.taxWithholdingRate(), kEps);

    Employee emp("E1", "Anna", "Clerk", 1000.0, 0); // monthly = 1000
    Mechanic mech("M1", "Boris", 2000.0, 0, "General", 2); // monthly = 2000 + 150 = 2150
    // net(emp) = 1000 * 1.10 * 0.87 = 957.0
    CHECK_CLOSE(957.0, pm.calculateNetSalary(emp), kEps);

    std::vector<Employee*> staff = {&emp, nullptr, &mech};
    const double expectedMonthlyGross = (1000.0 + 2150.0) * 1.10; // 3465.0
    CHECK_CLOSE(expectedMonthlyGross * 12.0, pm.estimateAnnualPayroll(staff), kEps);

    double lowBalance = 1000.0;
    CHECK_THROW(pm.processPayroll(staff, lowBalance), InsufficientBudgetException);
    double negBalance = -10.0;
    CHECK_THROW(pm.processPayroll(staff, negBalance), InvalidLogisticsDataException);

    double balance = 10000.0;
    CHECK_CLOSE(expectedMonthlyGross, pm.processPayroll(staff, balance), kEps);
    CHECK_CLOSE(10000.0 - expectedMonthlyGross, balance, kEps);
    CHECK_CLOSE(expectedMonthlyGross, pm.totalPaidYtd(), kEps);

    CHECK_THROW(PayrollManager("", 5, 13), InvalidLogisticsDataException);
    CHECK_THROW(PayrollManager("HR", -1, 13), InvalidLogisticsDataException);
    CHECK_THROW(PayrollManager("HR", 101, 13), InvalidLogisticsDataException);
    CHECK_THROW(PayrollManager("HR", 5, -1), InvalidLogisticsDataException);
    CHECK_THROW(PayrollManager("HR", 5, 81), InvalidLogisticsDataException);

    // ProfitAnalyzer
    ProfitAnalyzer pa("Q3-2026");
    CHECK_EQUAL("Q3-2026", pa.periodLabel());
    CHECK_CLOSE(0.0, pa.calculateProfitMarginPercent(), kEps); // при нулевой выручке -> 0.0

    pa.recordFinancials(50000.0, 10000.0, 5000.0, 15000.0);
    CHECK_CLOSE(50000.0, pa.revenueTotal(), kEps);
    CHECK_CLOSE(10000.0, pa.fuelExpenseTotal(), kEps);
    CHECK_CLOSE(5000.0, pa.maintenanceExpenseTotal(), kEps);
    CHECK_CLOSE(15000.0, pa.payrollExpenseTotal(), kEps);

    // Gross = 20000, Tax(18%) = 3600, Net = 16400, Margin = 40%
    CHECK_CLOSE(16400.0, pa.calculateNetProfit(tax), kEps);
    CHECK_CLOSE(40.0, pa.calculateProfitMarginPercent(), kEps);

    std::string summary = pa.generateFinancialSummary(tax);
    CHECK(containsText(summary, "Financial Summary [Q3-2026] (BY)"));
    CHECK(containsText(summary, "Net Profit:"));
    CHECK(containsText(summary, "16400.00"));

    CHECK_THROW(pa.recordFinancials(-1, 0, 0, 0), InvalidLogisticsDataException);
    CHECK_THROW(pa.recordFinancials(0, -1, 0, 0), InvalidLogisticsDataException);
    CHECK_THROW(pa.recordFinancials(0, 0, -1, 0), InvalidLogisticsDataException);
    CHECK_THROW(pa.recordFinancials(0, 0, 0, -1), InvalidLogisticsDataException);
    CHECK_THROW(ProfitAnalyzer(""), InvalidLogisticsDataException);
}

} // SUITE(FinanceAndInsuranceSuite)

// ============================================================================
// SUITE 10: Аналитика, калькулятор маршрутов, диспетчерская и фасад компании
// ============================================================================
SUITE(AnalyticsAndCompanySuite) {

TEST(FuelEfficiencyAndFleetPerformanceMetrics) {
    FuelEfficiencyMetrics fem("FUEL-Q2", 1.80, 2.68);
    CHECK_EQUAL("FUEL-Q2", fem.reportId());
    CHECK_CLOSE(1.80, fem.fuelPricePerLiter(), kEps);
    CHECK_CLOSE(2.68, fem.co2KgPerLiter(), kEps);
    CHECK_CLOSE(0.0, fem.calculateAverageLitersPer100Km(), kEps);

    fem.recordTrip(400.0, 120.0);
    fem.recordTrip(600.0, 180.0);
    CHECK_CLOSE(1000.0, fem.totalDistanceKm(), kEps);
    CHECK_CLOSE(300.0, fem.totalFuelLiters(), kEps);
    CHECK_CLOSE(30.0, fem.calculateAverageLitersPer100Km(), kEps);
    CHECK_CLOSE(540.0, fem.calculateFuelCostTotal(), kEps);
    CHECK_CLOSE(804.0, fem.calculateCarbonFootprintKg(), kEps);

    CHECK_THROW(fem.recordTrip(0.0, 10.0), InvalidLogisticsDataException);
    CHECK_THROW(fem.recordTrip(100.0, 0.0), InvalidLogisticsDataException);
    CHECK_THROW(FuelEfficiencyMetrics("", 1.5, 2.6), InvalidLogisticsDataException);
    CHECK_THROW(FuelEfficiencyMetrics("F", 0.0, 2.6), InvalidLogisticsDataException);
    CHECK_THROW(FuelEfficiencyMetrics("F", 1.5, 0.0), InvalidLogisticsDataException);

    FleetPerformanceReport fpr("2026-Q2");
    CHECK_EQUAL("2026-Q2", fpr.reportPeriod());
    CHECK_EQUAL(0, fpr.completedOrders());
    CHECK_EQUAL(0, fpr.onTimeOrders());
    CHECK_CLOSE(0.0, fpr.totalRevenue(), kEps);
    CHECK_CLOSE(0.0, fpr.averageLoadFactorPercent(), kEps);
    CHECK_CLOSE(0.0, fpr.calculateOnTimeRatePercent(), kEps);
    CHECK_CLOSE(0.0, fpr.calculateRevenuePerOrder(), kEps);

    fpr.recordOrderOutcome(true, 2000.0, 80.0);
    fpr.recordOrderOutcome(true, 3000.0, 90.0);
    fpr.recordOrderOutcome(false, 1000.0, 70.0);
    CHECK_EQUAL(3, fpr.completedOrders());
    CHECK_EQUAL(2, fpr.onTimeOrders());
    CHECK_CLOSE(6000.0, fpr.totalRevenue(), kEps);
    CHECK_CLOSE(80.0, fpr.averageLoadFactorPercent(), kEps);
    CHECK_CLOSE(2000.0, fpr.calculateRevenuePerOrder(), kEps);
    CHECK_CLOSE(200.0 / 3.0, fpr.calculateOnTimeRatePercent(), kEps);
    CHECK(fpr.isMeetingSla(60.0));
    CHECK(!fpr.isMeetingSla(90.0));

    CHECK_THROW(fpr.recordOrderOutcome(true, -1.0, 50.0), InvalidLogisticsDataException);
    CHECK_THROW(fpr.recordOrderOutcome(true, 100.0, -1.0), InvalidLogisticsDataException);
    CHECK_THROW(fpr.recordOrderOutcome(true, 100.0, 101.0), InvalidLogisticsDataException);
    CHECK_THROW(fpr.isMeetingSla(-1.0), InvalidLogisticsDataException);
    CHECK_THROW(fpr.isMeetingSla(101.0), InvalidLogisticsDataException);
    CHECK_THROW(FleetPerformanceReport(""), InvalidLogisticsDataException);
}

TEST(RouteCostEstimatorAllCargoTypesAndComparison) {
    RouteCostEstimator est(2.0, 0.10, 1.50, 400.0);
    CHECK_CLOSE(2.0, est.baseRatePerKm(), kEps);
    CHECK_CLOSE(0.10, est.weightSurchargePerKg(), kEps);
    CHECK_CLOSE(1.50, est.expressMultiplier(), kEps);
    CHECK_CLOSE(400.0, est.hazmatFlatFee(), kEps);

    Route shortRoute("RT-SHORT", makeMinskAddress(), makeBrestAddress(), 300.0, 40.0, true);
    Route longRoute("RT-LONG", makeMinskAddress(), makeWarsawAddress(), 600.0, 90.0, true);
    Route closedRoute("RT-CLOSED", makeMinskAddress(), makeWarsawAddress(), 400.0, 50.0, false);

    Truck truck("TRK-EST", "EE 1000-7", 20000.0, 800.0, 30.0);
    Cargo plain("EC-1", "Standard", CargoDimensions(100, 100, 100, 500.0), 5000.0);
    ExpressCargo expr("EC-2", "Urgent", CargoDimensions(100, 100, 100, 500.0),
                      5000.0, 10.0, "Priority", 50.0, true);
    HazardousCargo haz("EC-3", "Chemicals", CargoDimensions(100, 100, 100, 500.0),
                       5000.0, 3, "UN1203", false, true);

    // Базовый расчёт: 300*2 + 500*0.1 + (300/100*30)*2.0 + 40 + handlingFee(25+200+10=235)
    // = 600 + 50 + 180 + 40 + 235 = 1105
    CHECK_CLOSE(1105.0, est.estimateShipmentCost(plain, shortRoute, truck, 2.0), kEps);

    // ExpressCargo: (600 + 50 + 180 + 40 + expr.handling) * 1.5
    const double exprBase = 600.0 + 50.0 + 180.0 + 40.0 + expr.calculateHandlingFee();
    CHECK_CLOSE(exprBase * 1.5, est.estimateShipmentCost(expr, shortRoute, truck, 2.0), kEps);

    // HazardousCargo: (600 + 50 + 180 + 40 + haz.handling) + 400
    const double hazBase = 600.0 + 50.0 + 180.0 + 40.0 + haz.calculateHandlingFee();
    CHECK_CLOSE(hazBase + 400.0, est.estimateShipmentCost(haz, shortRoute, truck, 2.0), kEps);

    // Сравнение маршрутов в обоих порядках (costA <= costB и costA > costB)
    std::string cmp1 = est.compareRoutes(shortRoute, longRoute, plain, truck, 2.0);
    CHECK(containsText(cmp1, "RT-SHORT"));
    CHECK(containsText(cmp1, "savings:"));
    std::string cmp2 = est.compareRoutes(longRoute, shortRoute, plain, truck, 2.0);
    CHECK(containsText(cmp2, "RT-SHORT"));

    // Точка безубыточности: 800 / (1 - 0.20) = 1000
    CHECK_CLOSE(1000.0, est.calculateBreakEvenPrice(800.0, 20.0), kEps);

    CHECK_THROW(est.estimateShipmentCost(plain, closedRoute, truck, 2.0), RouteUnavailableException);
    CHECK_THROW(est.estimateShipmentCost(plain, shortRoute, truck, 0.0), InvalidLogisticsDataException);
    CHECK_THROW(est.calculateBreakEvenPrice(-1.0, 20.0), InvalidLogisticsDataException);
    CHECK_THROW(est.calculateBreakEvenPrice(100.0, -1.0), InvalidLogisticsDataException);
    CHECK_THROW(est.calculateBreakEvenPrice(100.0, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(RouteCostEstimator(0.0, 0.1, 1.2, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(RouteCostEstimator(1.5, -0.1, 1.2, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(RouteCostEstimator(1.5, 0.1, 0.9, 100.0), InvalidLogisticsDataException);
    CHECK_THROW(RouteCostEstimator(1.5, 0.1, 1.2, -1.0), InvalidLogisticsDataException);
}

TEST(DispatchCenterRoutingDelaysAndExceptions) {
    DispatchCenter dc("Minsk Central", TrafficMonitor("M1", 1.0, 80.0), NotificationService("DC-Ntf", true));
    CHECK_EQUAL("Minsk Central", dc.centerName());
    CHECK_EQUAL(std::size_t{0}, dc.activeRoutes().size());
    CHECK_EQUAL(0, dc.activeDispatchesCount());

    Route openRt("RT-DC1", makeMinskAddress(), makeBrestAddress(), 320.0, 30.0, true);
    Route closedRt("RT-DC2", makeMinskAddress(), makeWarsawAddress(), 500.0, 60.0, false);
    dc.registerRoute(openRt);
    dc.registerRoute(closedRt);
    CHECK_EQUAL(std::size_t{2}, dc.activeRoutes().size());
    CHECK_EQUAL("RT-DC1", dc.findRouteByCode("RT-DC1").routeCode());
    CHECK_THROW(dc.findRouteByCode("RT-404"), RouteUnavailableException);

    DriverLicense ce("BY-CE-DC", "CE", 2020, 2030, true, 0);
    Driver drv("DRV-DC", "Max Petrov", 2500.0, 5, ce);
    Truck truck("TRK-DC", "DC 1111-7", 15000.0, 600.0, 25.0);
    Cargo cargo("CRG-DC", "Machinery", CargoDimensions(100, 100, 100, 3000.0), 10000.0);
    ShipmentOrder order("ORD-DC", "CUST-DC", "CRG-DC", makeMinskAddress(), makeBrestAddress(), 1200.0);

    // Отказ при закрытом маршруте
    CHECK_THROW(dc.dispatchOrder(order, truck, drv, cargo, "RT-DC2", 2026), RouteUnavailableException);

    // Отказ при неисправном транспорте
    truck.sendToMaintenance();
    CHECK_THROW(dc.dispatchOrder(order, truck, drv, cargo, "RT-DC1", 2026), MaintenanceRequiredException);
    truck.completeMaintenance();

    // Сообщаем о задержке в коридоре (congestion = 1.25 -> 320/80 * 1.25 = 5.0 ч)
    dc.reportCorridorDelay(1.25, 9.0);
    CHECK(dc.trafficMonitor().incidentActive());

    double eta = dc.dispatchOrder(order, truck, drv, cargo, "RT-DC1", 2026);
    CHECK_CLOSE(5.0, eta, kEps);
    CHECK_EQUAL("IN_TRANSIT", order.status());
    CHECK_EQUAL(1, dc.activeDispatchesCount());
    CHECK_EQUAL(1, dc.notificationService().countPendingNotifications());

    CHECK_THROW(DispatchCenter(""), InvalidLogisticsDataException);
}

TEST(LogisticsCompanyEdgeCasesAndValidation) {
    Address hq = makeMinskAddress();
    CHECK_THROW(LogisticsCompany("", hq, 50000.0), InvalidLogisticsDataException);

    // Конструктор с малым начальным балансом (< 20000 -> резерв = 10%)
    LogisticsCompany smallCo("MiniTrans", hq, 10000.0);
    CHECK_CLOSE(1000.0, smallCo.finance().reserveMinimum(), kEps);

    // Пустой штат в runMonthlyPayroll (ветка paid == 0.0)
    std::vector<Employee*> emptyStaff;
    CHECK_CLOSE(0.0, smallCo.runMonthlyPayroll(emptyStaff), kEps);

    // Проверка const-геттеров фасада
    const LogisticsCompany& constRef = smallCo;
    CHECK_EQUAL("MiniTrans", constRef.companyName());
    CHECK_EQUAL("Minsk", constRef.headquarters().city());
    CHECK_EQUAL(std::size_t{0}, constRef.fleet().vehicles().size());
    CHECK_EQUAL(std::size_t{0}, constRef.warehouses().size());
    CHECK_EQUAL(std::size_t{0}, constRef.schedule().activeOrders().size());
    CHECK_CLOSE(10000.0, constRef.finance().companyBalance(), kEps);
    CHECK_EQUAL("BY", constRef.taxCalculator().jurisdiction());
    CHECK_CLOSE(0.0, constRef.payrollManager().totalPaidYtd(), kEps);
    CHECK_CLOSE(0.0, constRef.profitAnalyzer().revenueTotal(), kEps);
    CHECK_CLOSE(0.0, constRef.fuelMetrics().totalDistanceKm(), kEps);
    CHECK_EQUAL(0, constRef.performanceReport().completedOrders());
    CHECK_EQUAL(0, constRef.supportDesk().openTicketsCount());
    CHECK_EQUAL(0, constRef.dispatchCenter().activeDispatchesCount());

    // Проверка нехватки кредитного лимита клиента и пустого orderId в createAndQuoteOrder
    Route rt("RT-SMALL", makeMinskAddress(), makeWarsawAddress(), 500.0, 80.0, true);
    smallCo.dispatchCenter().registerRoute(rt);
    Truck truck("TRK-SM", "SM 0001-7", 20000.0, 800.0, 30.0);
    Cargo cargo("CRG-SM", "Steel", CargoDimensions(100, 100, 100, 2000.0), 10000.0);
    Customer poorCustomer("CUST-POOR", "Micro LLC", "p@micro.by", hq, 100.0);

    CHECK_THROW(smallCo.createAndQuoteOrder(poorCustomer, cargo, "", "RT-SMALL", truck),
                InvalidLogisticsDataException);
    CHECK_THROW(smallCo.createAndQuoteOrder(poorCustomer, cargo, "ORD-FAIL", "RT-SMALL", truck),
                InsufficientBudgetException);

    // Проверка просроченной страховки в executeShipmentWorkflow
    DriverLicense ce("BY-CE-SM", "CE", 2020, 2030, false, 0);
    Driver drv("DRV-SM", "Ivan", 2000.0, 2, ce);
    InsurancePolicy expiredPol("POL-EXP", "CRG-SM", 50000.0, 500.0, 2024, true);
    CHECK_THROW(smallCo.executeShipmentWorkflow("ORD-NO", truck, drv, cargo, expiredPol, "RT-SMALL", 2026),
                InsuranceExpiredException);

    // Проверка нехватки средств компании при выплате зарплаты
    Employee expensive("EXP-EMP", "CEO", "Director", 50000.0, 10);
    std::vector<Employee*> richStaff = {&expensive};
    CHECK_THROW(smallCo.runMonthlyPayroll(richStaff), InsufficientBudgetException);
}

TEST(LogisticsCompanyFullEndToEndIntegrationWorkflow) {
    Address minsk = makeMinskAddress();
    Address brest = makeBrestAddress();
    Address warsaw = makeWarsawAddress();

    // 1. Создание логистической компании
    LogisticsCompany company("BelEuroLogistics", minsk, 300000.0);
    CHECK_EQUAL("BelEuroLogistics", company.companyName());
    CHECK_CLOSE(300000.0, company.finance().companyBalance(), kEps);

    // 2. Складская инфраструктура: склад, зона, стеллаж, рампа, приём и аудит груза
    Warehouse hub("WH-MINSK-01", "Minsk Logistics Hub", minsk, 100000.0);
    StorageZone coldZone("Z-COLD", "ColdChain", 4.0, 5, false);
    coldZone.addRack(StorageRack("R-C1", 10000.0, 4));
    hub.addStorageZone(coldZone);
    hub.addLoadingDock(LoadingDock(1, 20.0, 15.0));

    PerishableCargo pharma("CRG-PHARMA", "Insulin Batch", CargoDimensions(120, 100, 100, 2000.0),
                           40000.0, 2.0, 6.0, 72.0);
    InventoryRecord invRec = hub.receiveCargo(pharma, "Z-COLD");
    CHECK_EQUAL("CRG-PHARMA", invRec.cargoId());
    CHECK_EQUAL(1, hub.auditAllRecords());
    company.addWarehouse(hub);
    CHECK_EQUAL(std::size_t{1}, company.warehouses().size());
    CHECK_CLOSE(2000.0, company.warehouses()[0].calculateCurrentInventoryKg(), kEps);

    // 3. Автопарк и маршруты
    RefrigeratedTruck reefer("REEF-E2E", "AE 7777-7", 15000.0, 700.0, 28.0, 4.0, -20.0, 10.0, true);
    company.fleet().registerVehicle(&reefer);
    company.fleet().addTrailer(Trailer("TRL-E2E", "ReeferTrailer", 20000.0));
    CHECK(company.fleet().findAvailableVehicleForCargo(pharma) == &reefer);

    Route intlRoute("RT-MSQ-WAW", minsk, warsaw, 520.0, 120.0, true);
    intlRoute.addWaypoint(Waypoint("WP-BREST", "Brest Border", brest, 4.5, true));
    company.dispatchCenter().registerRoute(intlRoute);

    // 4. Клиент с программой лояльности Silver и создание заказа
    LoyaltyProgram silverLoyalty("LOYAL-VIP", 600); // Silver -> 5% скидка
    Customer client("CUST-MED", "MedPharm Europe", "supply@medpharm.eu", warsaw, 50000.0, silverLoyalty);

    ShipmentOrder order = company.createAndQuoteOrder(client, pharma, "ORD-E2E-01", "RT-MSQ-WAW", reefer);
    CHECK_EQUAL("CREATED", order.status());
    CHECK(order.quotedPrice() > 0.0);
    CHECK_CLOSE(order.quotedPrice(), client.balanceDue(), kEps);
    CHECK(client.loyalty().points() > 600);

    // 5. Выполнение рейса (проверка страховки, диспетчеризация, топливо, финансы, SLA)
    DriverLicense driverLic("BY-CE-E2E", "CE", 2021, 2031, true, 0);
    Driver driver("DRV-E2E", "Dmitry Volkov", 2800.0, 6, driverLic, 9.0, 4.9);
    InsurancePolicy policy("POL-E2E-26", "CRG-PHARMA", 100000.0, 950.0, 2026, true);

    const double fuelUsed = company.executeShipmentWorkflow(
        "ORD-E2E-01", reefer, driver, pharma, policy, "RT-MSQ-WAW", 2026);
    CHECK(fuelUsed > 100.0);
    CHECK_CLOSE(0.0, reefer.currentLoadKg(), kEps);
    CHECK_EQUAL("DELIVERED", company.schedule().findOrderById("ORD-E2E-01").status());
    CHECK_EQUAL(1, company.performanceReport().completedOrders());
    CHECK_CLOSE(100.0, company.performanceReport().calculateOnTimeRatePercent(), kEps);
    CHECK(company.performanceReport().isMeetingSla(90.0));
    CHECK(company.fuelMetrics().calculateCarbonFootprintKg() > 0.0);

    // 6. Выставление и оплата счёта с НДС 20%
    Invoice settled = company.settleOrderInvoice("ORD-E2E-01", "INV-E2E-01", "PAY-E2E-01", client);
    CHECK(settled.isPaid());
    CHECK_CLOSE(order.quotedPrice(), settled.subtotal(), kEps);
    CHECK_CLOSE(order.quotedPrice() * 0.20, settled.taxAmount(), kEps);
    CHECK_CLOSE(0.0, client.balanceDue(), kEps);
    CHECK_CLOSE(settled.calculateTotalDue(), company.finance().totalRevenue(), kEps);
    CHECK_CLOSE(order.quotedPrice(), company.profitAnalyzer().revenueTotal(), kEps);

    // 7. Начисление месячной зарплаты полиморфному штату
    Dispatcher disp("DISP-E2E", "Irina Novik", 2300.0, 4, "BY-PL");
    Logistician logi("LOG-E2E", "Oleg Savin", 2900.0, 5, "CILT-L3");
    Mechanic mech("MECH-E2E", "Sergey Krot", 2500.0, 7, "Reefer", 5);
    std::vector<Employee*> staff = {&driver, &disp, &logi, &mech};

    const double paidPayroll = company.runMonthlyPayroll(staff);
    CHECK(paidPayroll > 10000.0);
    CHECK_CLOSE(paidPayroll, company.payrollManager().totalPaidYtd(), kEps);
    CHECK_CLOSE(paidPayroll, company.profitAnalyzer().payrollExpenseTotal(), kEps);

    // 8. Обратная связь клиента и генерация сводного executive report
    company.supportDesk().submitFeedback(
        CustomerFeedback("FB-E2E", "CUST-MED", "ORD-E2E-01", 5, "Perfect cold-chain delivery"));
    CHECK_CLOSE(5.0, company.supportDesk().calculateAverageRating(), kEps);

    std::string report = company.generateExecutiveReport();
    CHECK(containsText(report, "EXECUTIVE REPORT: BelEuroLogistics"));
    CHECK(containsText(report, "Fleet: BelEuroLogistics Fleet (Hub: Minsk)"));
    CHECK(containsText(report, "DELIVERED=1"));
    CHECK(containsText(report, "SLA (90%): MET"));
    CHECK(containsText(report, "Avg Rating: 5.00/5.00"));
    CHECK(containsText(report, "Financial Summary [Q2-2026] (BY)"));
}

} // SUITE(AnalyticsAndCompanySuite)

int main() {
    return UnitTest::RunAllTests();
}

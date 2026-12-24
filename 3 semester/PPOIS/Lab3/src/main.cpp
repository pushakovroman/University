/**
 * @file main.cpp
 * @brief Интерактивное консольное приложение для системы «Транспорт и логистика» (Лабораторная работа №3).
 */

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <io.h>
#include <cstdio>
#endif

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
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr int kCurrentYear = 2026;

std::string trim(const std::string& input) {
    std::string cleaned = input;
    const std::string whitespace = " \t\r\n";
    for (;;) {
        const std::size_t start = cleaned.find_first_not_of(whitespace);
        if (start == std::string::npos) {
            return "";
        }
        cleaned.erase(0, start);
        if (cleaned.size() >= 3 &&
            static_cast<unsigned char>(cleaned[0]) == 0xEF &&
            static_cast<unsigned char>(cleaned[1]) == 0xBB &&
            static_cast<unsigned char>(cleaned[2]) == 0xBF) {
            cleaned.erase(0, 3);
            continue;
        }
        break;
    }
    const std::size_t end = cleaned.find_last_not_of(whitespace);
    return (end == std::string::npos) ? "" : cleaned.substr(0, end + 1);
}

bool readLineRaw(const std::string& prompt, std::string& outLine) {
    if (!prompt.empty()) {
        std::cout << prompt;
        std::cout.flush();
    }
    if (!std::getline(std::cin, outLine)) {
        outLine.clear();
        return false;
    }
    outLine = trim(outLine);
    return true;
}

std::string readStringOrDefault(const std::string& prompt, const std::string& defaultValue) {
    std::string line;
    if (!readLineRaw(prompt, line) || line.empty()) {
        return defaultValue;
    }
    return line;
}

int readIntOrDefault(const std::string& prompt, int defaultValue) {
    std::string line;
    if (!readLineRaw(prompt, line) || line.empty()) {
        return defaultValue;
    }
    try {
        std::size_t idx = 0;
        const int value = std::stoi(line, &idx);
        if (idx != line.size()) {
            std::cout << "  [Инфо] Некорректное целое число, применено значение по умолчанию: "
                      << defaultValue << "\n";
            return defaultValue;
        }
        return value;
    } catch (const std::exception&) {
        std::cout << "  [Инфо] Некорректное целое число, применено значение по умолчанию: "
                  << defaultValue << "\n";
        return defaultValue;
    }
}

double readDoubleOrDefault(const std::string& prompt, double defaultValue) {
    std::string line;
    if (!readLineRaw(prompt, line) || line.empty()) {
        return defaultValue;
    }
    std::replace(line.begin(), line.end(), ',', '.');
    try {
        std::size_t idx = 0;
        const double value = std::stod(line, &idx);
        if (idx != line.size() || !std::isfinite(value)) {
            std::cout << "  [Инфо] Некорректное число, применено значение по умолчанию: "
                      << defaultValue << "\n";
            return defaultValue;
        }
        return value;
    } catch (const std::exception&) {
        std::cout << "  [Инфо] Некорректное число, применено значение по умолчанию: "
                  << defaultValue << "\n";
        return defaultValue;
    }
}

void printSeparator(const std::string& title = "") {
    std::cout << "\n========================================================================\n";
    if (!title.empty()) {
        std::cout << "  " << title << "\n";
        std::cout << "========================================================================\n";
    }
}

std::string describeCargoCategory(const Cargo& cargo) {
    if (dynamic_cast<const HazardousCargo*>(&cargo) != nullptr) {
        return "Опасный (ADR)";
    }
    if (dynamic_cast<const PerishableCargo*>(&cargo) != nullptr) {
        return "Скоропортящийся";
    }
    if (dynamic_cast<const FragileCargo*>(&cargo) != nullptr) {
        return "Хрупкий";
    }
    if (dynamic_cast<const ExpressCargo*>(&cargo) != nullptr) {
        return "Экспресс";
    }
    return "Стандартный";
}

std::string describeVehicleCategory(const Vehicle& vehicle) {
    if (dynamic_cast<const RefrigeratedTruck*>(&vehicle) != nullptr) {
        return "Рефрижератор";
    }
    if (dynamic_cast<const Truck*>(&vehicle) != nullptr) {
        return "Магистральный тягач";
    }
    if (dynamic_cast<const DeliveryVan*>(&vehicle) != nullptr) {
        return "Городской фургон";
    }
    return "Транспорт";
}

struct OrderRecordMeta {
    std::string orderId;
    std::size_t cargoIndex;
    std::string routeCode;
    std::string vehicleId;
    bool settled;
};

struct AppContext {
    Address minskHq;
    Address minskWarehouseAddr;
    Address moscowAddr;
    Address warsawAddr;
    Address gomelAddr;
    Address customerAddr;

    Truck mainTruck;
    DeliveryVan cityVan;
    RefrigeratedTruck reeferTruck;
    Trailer euroTrailer;

    LoadingDock operationalDock1;

    Driver leadDriver;
    Driver reeferDriver;
    Dispatcher dispatcher;
    Logistician logistician;
    Mechanic mechanic;
    std::vector<Employee*> staffPtrs;

    std::vector<SparePart> spareParts;

    Customer mainCustomer;
    InsurancePolicy cargoPolicy;

    GPSTracker gpsTracker;
    ShipmentTracker shipmentTracker;
    NotificationService notifier;

    LogisticsCompany company;

    std::vector<std::unique_ptr<Cargo>> cargos;
    std::vector<OrderRecordMeta> orders;

    int nextCargoSeq;
    int nextOrderSeq;
    int nextInvoiceSeq;
    int nextMaintSeq;
    int nextEventSeq;
    int nextFeedbackSeq;
    int nextClaimSeq;
    int nextCustomsSeq;

    AppContext()
        : minskHq("Belarus", "Minsk", "Pr. Nezavisimosti 117", "220114",
                  GeoCoordinate(53.9006, 27.5590, 200.0, "BY-HM")),
          minskWarehouseAddr("Belarus", "Minsk", "Minskaya Ring Rd 18, Terminal A", "220075",
                             GeoCoordinate(53.8540, 27.6850, 195.0, "BY-HM")),
          moscowAddr("Russia", "Moscow", "Varshavskoye Hwy 125", "117545",
                     GeoCoordinate(55.7558, 37.6173, 156.0, "RU-MOW")),
          warsawAddr("Poland", "Warsaw", "ul. Pulawska 303", "02-785",
                     GeoCoordinate(52.2297, 21.0122, 113.0, "PL-MZ")),
          gomelAddr("Belarus", "Gomel", "Sovetskaya St 97", "246003",
                    GeoCoordinate(52.4345, 30.9754, 138.0, "BY-HO")),
          customerAddr("Belarus", "Minsk", "ul. Timiryazeva 65A", "220035",
                       GeoCoordinate(53.9210, 27.5100, 205.0, "BY-HM")),
          mainTruck("TRK-001", "AB 4821-7", 20000.0, 900.0, 32.0, 3, true, true, 4800.0),
          cityVan("VAN-102", "EK 9014-7", 2200.0, 110.0, 11.5, 16.0, true, true, 30),
          reeferTruck("REF-205", "CC 3150-7", 15000.0, 650.0, 28.0, 2.0, -22.0, 12.0, true),
          euroTrailer("TRL-501", "Curtainsider-Euro", 24000.0, 13.6),
          operationalDock1(1, 18.5, 14.0),
          leadDriver("DRV-01", "Алексей Соколов", 2400.0, 9,
                     DriverLicense("BY-CE-77412", "CE", 2021, 2031, true, 0), 10.0, 4.9),
          reeferDriver("DRV-02", "Дмитрий Ковалёв", 2200.0, 6,
                       DriverLicense("BY-CE-55190", "CE", 2022, 2032, false, 1), 10.0, 4.7),
          dispatcher("DSP-01", "Елена Морозова", 1900.0, 5, "BY-RU-PL"),
          logistician("LOG-01", "Максим Волков", 2100.0, 7, "CILT-L3"),
          mechanic("MCH-01", "Сергей Петров", 2000.0, 11, "Heavy Diesel & Reefer", 5),
          mainCustomer("CUST-001", "ООО «БелТехИмпорт»", "logistics@beltechimport.by",
                       customerAddr, 300000.0, LoyaltyProgram("LOYAL-VIP", 1200)),
          cargoPolicy("POL-2026-881", "CUST-001", 250000.0, 3200.0, 2028, true),
          gpsTracker("GPS-TRK-001", minskHq.coordinates(), 96.0),
          shipmentTracker("TRACK-MAIN", "ORD-1001"),
          notifier("TransEuro-Notifier", true),
          company("ТрансЕвроЛогистик", minskHq, 450000.0),
          nextCargoSeq(105),
          nextOrderSeq(1002),
          nextInvoiceSeq(5001),
          nextMaintSeq(301),
          nextEventSeq(1),
          nextFeedbackSeq(1),
          nextClaimSeq(1),
          nextCustomsSeq(701) {
        initializeDemoData();
    }

    void initializeDemoData() {
        // 1. Автопарк и сцепка полуприцепа
        euroTrailer.coupleToTruck(mainTruck);
        company.fleet().registerVehicle(&mainTruck);
        company.fleet().registerVehicle(&cityVan);
        company.fleet().registerVehicle(&reeferTruck);
        company.fleet().addTrailer(euroTrailer);

        // 2. Склад с 3 специализированными зонами, стеллажами и рампами
        Warehouse mainWh("WH-MSQ-01", "Терминал Минск-Восток", minskWarehouseAddr, 150000.0);

        StorageZone generalZone("Z-GEN", "General", 18.0, 8, false);
        generalZone.addRack(StorageRack("RACK-G1", 10000.0, 6));
        generalZone.addRack(StorageRack("RACK-G2", 10000.0, 6));
        generalZone.addRack(StorageRack("RACK-G3", 10000.0, 6));

        StorageZone coldZone("Z-COLD", "Refrigerated", 2.0, 6, false);
        coldZone.addRack(StorageRack("RACK-C1", 8000.0, 5));
        coldZone.addRack(StorageRack("RACK-C2", 8000.0, 5));

        StorageZone adrZone("Z-ADR", "Hazardous", 15.0, 4, true);
        adrZone.addRack(StorageRack("RACK-H1", 6000.0, 4));
        adrZone.addRack(StorageRack("RACK-H2", 6000.0, 4));

        mainWh.addStorageZone(generalZone);
        mainWh.addStorageZone(coldZone);
        mainWh.addStorageZone(adrZone);
        mainWh.addLoadingDock(LoadingDock(1, 18.5, 14.0));
        mainWh.addLoadingDock(LoadingDock(2, 14.0, 10.0));
        company.addWarehouse(mainWh);

        // 3. Маршруты с контрольными точками
        Route m1Route("M1-MIN-MSK", minskHq, moscowAddr, 715.0, 65.0, true);
        m1Route.addWaypoint(Waypoint(
            "WP-M1-1", "Орша (Транзитный узел)",
            Address("Belarus", "Orsha", "M1 Highway km 540", "211391",
                    GeoCoordinate(54.5081, 30.4172, 192.0, "BY-VI")),
            3.0, true));
        m1Route.addWaypoint(Waypoint(
            "WP-M1-2", "Смоленск (Таможенный пост)",
            Address("Russia", "Smolensk", "M1 Highway km 410", "214000",
                    GeoCoordinate(54.7826, 32.0453, 240.0, "RU-SMO")),
            5.5, true));
        company.dispatchCenter().registerRoute(m1Route);

        Route e30Route("E30-MIN-WAR", minskHq, warsawAddr, 550.0, 95.0, true);
        e30Route.addWaypoint(Waypoint(
            "WP-E30-1", "Брест (Погранпереход Козловичи)",
            Address("Belarus", "Brest", "E30 Terminal", "224000",
                    GeoCoordinate(52.0976, 23.7341, 145.0, "BY-BR")),
            4.5, true));
        e30Route.addWaypoint(Waypoint(
            "WP-E30-2", "Тересполь (ЕС-таможня)",
            Address("Poland", "Terespol", "DK2 Border Gate", "21-550",
                    GeoCoordinate(52.0747, 23.6122, 134.0, "PL-LU")),
            5.5, true));
        company.dispatchCenter().registerRoute(e30Route);

        Route r23Route("R23-MIN-GOM", minskHq, gomelAddr, 310.0, 25.0, true);
        r23Route.addWaypoint(Waypoint(
            "WP-R23-1", "Бобруйск (Логистическая стоянка)",
            Address("Belarus", "Bobruisk", "M5 Highway km 145", "213800",
                    GeoCoordinate(53.1384, 29.2214, 157.0, "BY-MA")),
            2.0, false));
        r23Route.addWaypoint(Waypoint(
            "WP-R23-2", "Жлобин (Сортировочный пункт)",
            Address("Belarus", "Zhlobin", "M5 Highway km 215", "247210",
                    GeoCoordinate(52.8926, 30.0240, 140.0, "BY-HO")),
            3.2, true));
        company.dispatchCenter().registerRoute(r23Route);

        // 4. Персонал и запчасти
        leadDriver.startShift();
        reeferDriver.startShift();
        dispatcher.startShift();
        logistician.startShift();
        mechanic.startShift();

        staffPtrs = {&leadDriver, &reeferDriver, &dispatcher, &logistician, &mechanic};

        spareParts.emplace_back("SP-BRK-01", "Тормозные колодки Volvo FH", 185.0, 16, "HeavyTruck");
        spareParts.emplace_back("SP-FLT-02", "Комплект фильтров (масло/топливо)", 95.0, 24, "HeavyTruck");
        spareParts.emplace_back("SP-CLN-03", "Ремкомплект холодильной установки", 310.0, 8, "RefrigeratedTruck");

        // 5. Предзаполненные грузы на складе
        auto c1 = std::make_unique<FragileCargo>(
            "CRG-101", "Медицинские оптические сканеры",
            CargoDimensions(120.0, 80.0, 90.0, 650.0),
            42000.0, 2.5, "Foam-Crate", 4, true);
        c1->markInsured();
        company.warehouses()[0].receiveCargo(*c1, "Z-GEN");
        cargos.push_back(std::move(c1));

        auto c2 = std::make_unique<PerishableCargo>(
            "CRG-102", "Охлаждённые молочные продукты",
            CargoDimensions(120.0, 100.0, 110.0, 1800.0),
            16500.0, 0.0, 6.0, 48.0);
        c2->markInsured();
        company.warehouses()[0].receiveCargo(*c2, "Z-COLD");
        cargos.push_back(std::move(c2));

        auto c3 = std::make_unique<HazardousCargo>(
            "CRG-103", "Промышленный растворитель (UN1993)",
            CargoDimensions(110.0, 110.0, 120.0, 2400.0),
            28000.0, 3, "UN1993", false, true);
        c3->markInsured();
        company.warehouses()[0].receiveCargo(*c3, "Z-ADR");
        cargos.push_back(std::move(c3));

        auto c4 = std::make_unique<ExpressCargo>(
            "CRG-104", "Срочные комплектующие для ЦОД",
            CargoDimensions(100.0, 80.0, 70.0, 420.0),
            35000.0, 12.0, "Express-Prime", 120.0, true);
        c4->markInsured();
        company.warehouses()[0].receiveCargo(*c4, "Z-GEN");
        cargos.push_back(std::move(c4));

        // 6. Один готовый демонстрационный заказ в расписании (статус CREATED)
        company.createAndQuoteOrder(mainCustomer, *cargos[0], "ORD-1001", "M1-MIN-MSK", mainTruck);
        orders.push_back({"ORD-1001", 0, "M1-MIN-MSK", mainTruck.vehicleId(), false});
    }

    Vehicle* findVehiclePtr(const std::string& vehicleId) {
        return company.fleet().findVehicleById(vehicleId);
    }

    Driver& selectDriverForVehicle(const Vehicle& vehicle, const Cargo& cargo) {
        if (dynamic_cast<const HazardousCargo*>(&cargo) != nullptr ||
            vehicle.vehicleId() == mainTruck.vehicleId()) {
            return leadDriver;
        }
        return reeferDriver;
    }
};

void printMenu() {
    printSeparator("СИСТЕМА «ТРАНСПОРТ И ЛОГИСТИКА» — ТРАНСЕВРОЛОГИСТИК");
    std::cout << "  1. Просмотр автопарка, складов, маршрутов и персонала\n"
              << "  2. Приём нового груза на склад и проверка таможенной декларации\n"
              << "  3. Создание заказа, расчёт маршрута/стоимости и применение лояльности\n"
              << "  4. Выполнение рейса (назначение, погрузка, GPS-трекинг, доставка)\n"
              << "  5. Выставление и оплата счёта клиента + начисление зарплаты персоналу\n"
              << "  6. Техобслуживание транспорта механиком и списание запчастей\n"
              << "  7. Служба поддержки: отзыв клиента, претензия по повреждению и уведомления\n"
              << "  8. Демонстрация обработки исключений предметной области\n"
              << "  9. Итоговый аналитический отчёт компании (прибыль, топливо, CO2, SLA)\n"
              << "  0. Выход\n"
              << "------------------------------------------------------------------------\n";
}

// Пункт 1: Просмотр автопарка, складов, маршрутов и персонала
void handleViewOverview(AppContext& ctx) {
    printSeparator("1. ОБЗОР КОМПАНИИ, АВТОПАРКА, СКЛАДОВ, МАРШРУТОВ И ПЕРСОНАЛА");
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Компания: " << ctx.company.companyName() << "\n"
              << "Штаб-квартира: " << ctx.company.headquarters().formatFullAddress() << "\n"
              << "Баланс счёта (" << ctx.company.finance().accountNumber() << "): "
              << ctx.company.finance().companyBalance() << " у.е. (резерв: "
              << ctx.company.finance().reserveMinimum() << " у.е.)\n"
              << "Активных заказов в расписании: " << ctx.company.schedule().activeOrders().size()
              << " / " << ctx.company.schedule().maxDailyOrders() << "\n";

    std::cout << "\n[АВТОПАРК: " << ctx.company.fleet().fleetName()
              << " | Хаб: " << ctx.company.fleet().activeHubCity()
              << " | Суммарная грузоподъёмность: "
              << ctx.company.fleet().calculateTotalFleetCapacityKg() << " кг]\n";

    for (const Vehicle* v : ctx.company.fleet().vehicles()) {
        if (v == nullptr) {
            continue;
        }
        std::cout << "  - " << v->vehicleId() << " [" << describeVehicleCategory(*v) << "] "
                  << "Г/Н: " << v->licensePlate()
                  << " | Загрузка: " << v->currentLoadKg() << "/" << v->maxPayloadKg() << " кг"
                  << " | Топливо: " << v->currentFuelLiters() << "/" << v->fuelCapacityLiters() << " л"
                  << " | Пробег: " << v->odometerKm() << " км"
                  << " | ТО: " << (v->inMaintenance() ? "В РЕМОНТЕ" : (v->isMaintenanceDue() ? "ТРЕБУЕТСЯ" : "ОК"));

        if (const auto* trk = dynamic_cast<const Truck*>(v)) {
            std::cout << " | Осей: " << trk->axleCount()
                      << " | ADR: " << (trk->hasAdrPermit() ? "Да" : "Нет")
                      << " | Прицеп: " << (trk->trailerAttached() ? "Сцеплен" : "Нет");
        } else if (const auto* van = dynamic_cast<const DeliveryVan*>(v)) {
            std::cout << " | Объём: " << van->cargoVolumeM3() << " м3"
                      << " | Центр города: " << (van->canEnterCityCenter() ? "Разрешён" : "Запрещён");
        } else if (const auto* ref = dynamic_cast<const RefrigeratedTruck*>(v)) {
            std::cout << " | Темп.: " << ref->currentTempC() << " C ["
                      << ref->minSupportedTempC() << ".." << ref->maxSupportedTempC() << "]"
                      << " | Холодильник: " << (ref->coolingUnitActive() ? "Вкл" : "Выкл");
        }
        std::cout << "\n";
    }

    std::cout << "  Полуприцепы:\n";
    for (const Trailer& trl : ctx.company.fleet().trailers()) {
        std::cout << "    * " << trl.trailerId() << " (" << trl.trailerType()
                  << ", длина " << trl.lengthMeters() << " м, макс. " << trl.maxWeightKg()
                  << " кг, остаток " << trl.remainingCapacityKg() << " кг, статус: "
                  << (trl.isCoupled() ? "сцеплен" : "свободен") << ")\n";
    }

    std::cout << "\n[СКЛАДЫ И ЗОНЫ ХРАНЕНИЯ]\n";
    for (const Warehouse& wh : ctx.company.warehouses()) {
        std::cout << "  Склад " << wh.warehouseCode() << " — " << wh.name() << "\n"
                  << "    Адрес: " << wh.address().formatFullAddress() << "\n"
                  << "    Загрузка склада: " << wh.calculateCurrentInventoryKg()
                  << " / " << wh.maxTotalCapacityKg() << " кг | Инвентарных записей: "
                  << wh.records().size() << "\n";
        for (const StorageZone& z : wh.zones()) {
            std::cout << "    * Зона " << z.zoneCode() << " (" << z.zoneType()
                      << ") | t=" << z.targetTempC() << " C | ADR=" << (z.hazmatCertified() ? "Да" : "Нет")
                      << " | Стеллажей: " << z.racks().size() << "/" << z.maxRacks()
                      << " | Вес: " << z.calculateZoneLoadKg() << " кг\n";
        }
        std::cout << "    * Погрузочные рампы (" << wh.docks().size() << " шт.): ";
        for (const LoadingDock& d : wh.docks()) {
            std::cout << "Рампа #" << d.dockNumber() << " (" << d.throughputTonsPerHour()
                      << " т/ч, до " << d.maxVehicleLengthM() << " м) ";
        }
        std::cout << "\n";
    }

    std::cout << "\n[МАРШРУТЫ И КОНТРОЛЬНЫЕ ТОЧКИ]\n";
    const TrafficMonitor& traffic = ctx.company.dispatchCenter().trafficMonitor();
    std::cout << "  Монитор трафика (" << traffic.corridorName() << "): коэф. загрузки "
              << traffic.congestionFactor() << ", ср. скорость " << traffic.averageSpeedKmh() << " км/ч\n";
    for (const Route& r : ctx.company.dispatchCenter().activeRoutes()) {
        const double totalDist = r.calculateTotalDistanceKm();
        std::cout << "  - " << r.routeCode() << ": " << r.origin().city() << " (" << r.origin().country()
                  << ") -> " << r.destination().city() << " (" << r.destination().country() << ")"
                  << " | Дистанция: " << totalDist << " км | Сборы: " << r.tollCost() << " у.е."
                  << " | Статус: " << (r.isOpen() ? "Открыт" : "Закрыт");
        if (r.isOpen()) {
            std::cout << " | Оценка времени: " << r.estimateDurationHours(traffic) << " ч";
        }
        std::cout << "\n";
        for (const Waypoint& wp : r.waypoints()) {
            std::cout << "      -> [" << wp.waypointId() << "] " << wp.name()
                      << " (план " << wp.plannedArrivalHour() << " ч, таможня: "
                      << (wp.requiresCustomsCheck(r.origin()) ? "требуется" : "нет") << ")\n";
        }
    }

    std::cout << "\n[ПЕРСОНАЛ КОМПАНИИ]\n";
    for (const Employee* emp : ctx.staffPtrs) {
        std::cout << "  - " << emp->employeeId() << " | " << emp->fullName()
                  << " (" << emp->role() << ", стаж " << emp->yearsOfExperience() << " лет)"
                  << " | Смена: " << (emp->isOnDuty() ? "На смене" : "Отдых")
                  << " | З/П брутто: " << emp->calculateMonthlySalary() << " у.е.\n";
    }
    std::cout << "  Права основного водителя: " << ctx.leadDriver.license().licenseNumber()
              << " (кат. " << ctx.leadDriver.license().category()
              << ", до " << ctx.leadDriver.license().expiryYear()
              << ", ADR: " << (ctx.leadDriver.license().adrEndorsed() ? "Да" : "Нет")
              << ", рейтинг безопасности: " << ctx.leadDriver.safetyRating() << ")\n";

    std::cout << "\n[КЛИЕНТ, СТРАХОВАНИЕ И СКЛАД ЗАПЧАСТЕЙ]\n";
    std::cout << "  Клиент: " << ctx.mainCustomer.customerId() << " — " << ctx.mainCustomer.companyName()
              << " (" << ctx.mainCustomer.contactEmail() << ")\n"
              << "    Кредитный лимит: " << ctx.mainCustomer.creditLimit()
              << " у.е. | Текущий долг: " << ctx.mainCustomer.balanceDue() << " у.е.\n"
              << "    Лояльность: " << ctx.mainCustomer.loyalty().tierName()
              << " (" << ctx.mainCustomer.loyalty().points() << " баллов, скидка "
              << ctx.mainCustomer.loyalty().discountPercent() << "%)\n"
              << "  Страховой полис: " << ctx.cargoPolicy.policyNumber()
              << " | Покрытие: " << ctx.cargoPolicy.coverageLimit()
              << " у.е. | Действует до: " << ctx.cargoPolicy.expiryYear() << "\n"
              << "  Запчасти на складе:\n";
    for (const SparePart& sp : ctx.spareParts) {
        std::cout << "    * " << sp.partNumber() << " — " << sp.partName()
                  << " | Остаток: " << sp.stockQuantity() << " шт. x " << sp.unitCost()
                  << " = " << sp.calculateTotalStockValue() << " у.е.\n";
    }

    std::cout << "\n[ЗАРЕГИСТРИРОВАННЫЕ ГРУЗЫ (" << ctx.cargos.size() << " шт.)]\n";
    for (std::size_t i = 0; i < ctx.cargos.size(); ++i) {
        const Cargo& c = *ctx.cargos[i];
        std::cout << "  " << (i + 1) << ") " << c.cargoId() << " [" << describeCargoCategory(c) << "] "
                  << c.description() << " | Вес: " << c.dimensions().weightKg()
                  << " кг | Ценность: " << c.declaredValue() << " у.е.\n";
    }
}

// Пункт 2: Приём нового груза на склад и проверка таможенной декларации
void handleReceiveCargoAndCustoms(AppContext& ctx) {
    printSeparator("2. ПРИЁМ НОВОГО ГРУЗА НА СКЛАД И ТАМОЖЕННАЯ ДЕКЛАРАЦИЯ");
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Выберите тип принимаемого груза:\n"
              << "  1. Стандартный груз\n"
              << "  2. Хрупкий груз (FragileCargo)\n"
              << "  3. Скоропортящийся груз (PerishableCargo)\n"
              << "  4. Опасный груз ADR (HazardousCargo)\n"
              << "  5. Экспресс-груз (ExpressCargo)\n";
    const int cargoType = readIntOrDefault("Тип груза [2]: ", 2);

    const std::string cargoId = "CRG-" + std::to_string(ctx.nextCargoSeq);
    std::string defaultDesc = "Партия электронного оборудования";
    std::string defaultZone = "Z-GEN";
    if (cargoType == 3) {
        defaultDesc = "Охлаждённые фармпрепараты";
        defaultZone = "Z-COLD";
    } else if (cargoType == 4) {
        defaultDesc = "Литий-ионные промышленные аккумуляторы";
        defaultZone = "Z-ADR";
    } else if (cargoType == 5) {
        defaultDesc = "Срочные серверные модули";
    }

    const std::string description = readStringOrDefault(
        "Описание груза [" + defaultDesc + "]: ", defaultDesc);
    const double weightKg = readDoubleOrDefault("Масса груза, кг [480]: ", 480.0);
    const double declaredValue = readDoubleOrDefault("Объявленная ценность, у.е. [22000]: ", 22000.0);
    const std::string zoneCode = readStringOrDefault(
        "Зона склада (Z-GEN / Z-COLD / Z-ADR) [" + defaultZone + "]: ", defaultZone);

    try {
        CargoDimensions dims(120.0, 90.0, 85.0, weightKg);
        std::unique_ptr<Cargo> newCargo;

        switch (cargoType) {
            case 1:
                newCargo = std::make_unique<Cargo>(cargoId, description, dims, declaredValue, 2, true);
                break;
            case 3:
                newCargo = std::make_unique<PerishableCargo>(
                    cargoId, description, dims, declaredValue, 0.0, 6.0, 72.0);
                newCargo->markInsured();
                break;
            case 4:
                newCargo = std::make_unique<HazardousCargo>(
                    cargoId, description, dims, declaredValue, 9, "UN3480", false, true);
                newCargo->markInsured();
                break;
            case 5:
                newCargo = std::make_unique<ExpressCargo>(
                    cargoId, description, dims, declaredValue, 14.0, "Priority-24", 150.0, true);
                newCargo->markInsured();
                break;
            case 2:
            default:
                newCargo = std::make_unique<FragileCargo>(
                    cargoId, description, dims, declaredValue, 3.0, "ShockProof-Box", 4, true);
                newCargo->markInsured();
                break;
        }

        std::cout << "\n[Характеристики груза " << newCargo->cargoId() << "]\n"
                  << "  Категория: " << describeCargoCategory(*newCargo) << "\n"
                  << "  Объём: " << newCargo->dimensions().calculateVolumeCubicMeters() << " м3"
                  << " | Объёмный вес: " << newCargo->dimensions().calculateVolumetricWeightKg() << " кг\n"
                  << "  Стоимость обработки: " << newCargo->calculateHandlingFee() << " у.е."
                  << " | Оценка риска: " << newCargo->assessRiskScore()
                  << " | Спецтранспорт: " << (newCargo->requiresSpecialTransport() ? "Да" : "Нет") << "\n";

        InventoryRecord record = ctx.company.warehouses()[0].receiveCargo(*newCargo, zoneCode);
        record.incrementStorageTime(2.0);
        const int audited = ctx.company.warehouses()[0].auditAllRecords();

        std::cout << "\n[Приём на склад выполнен]\n"
                  << "  Запись учёта: " << record.recordId()
                  << " | Склад: " << record.warehouseCode()
                  << " | Зона: " << record.zoneCode() << "\n"
                  << "  Прогноз платы за 2 ч хранения: " << record.calculateStorageFee(8.5) << " у.е.\n"
                  << "  Проведено инспекций при аудите склада: " << audited << "\n";

        // Таможенная декларация для международной отправки
        std::cout << "\nОформление экспортной таможенной декларации:\n"
                  << "  1. Направление Минск (BY) -> Москва (RU)\n"
                  << "  2. Направление Минск (BY) -> Варшава (PL)\n";
        const int destChoice = readIntOrDefault("Направление для таможни [1]: ", 1);
        const Address& destAddr = (destChoice == 2) ? ctx.warsawAddr : ctx.moscowAddr;
        const std::string hsCode = readStringOrDefault("Код ТН ВЭД (HS-Code) [854231]: ", "854231");
        const double dutyRate = readDoubleOrDefault("Ставка пошлины, % [7.5]: ", 7.5);

        const std::string declNum = "DECL-2026-" + std::to_string(ctx.nextCustomsSeq++);
        CustomsDeclaration declaration(
            declNum, newCargo->cargoId(),
            ctx.minskHq.country(), destAddr.country(), hsCode, dutyRate);
        const double dutyAmount = declaration.clearCustoms(ctx.minskHq, destAddr, *newCargo);

        std::cout << "  Таможенная декларация " << declaration.declarationNumber()
                  << " ОДОБРЕНА (" << declaration.originCountry() << " -> "
                  << declaration.destinationCountry() << ", HS " << declaration.hsCode() << ")\n"
                  << "  Начислена таможенная пошлина: " << dutyAmount << " у.е.\n";

        ++ctx.nextCargoSeq;
        ctx.cargos.push_back(std::move(newCargo));
        std::cout << "  Груз добавлен в реестр и доступен для создания заказа в пункте 3.\n";
    } catch (const LogisticsException& ex) {
        std::cout << "\n[ОШИБКА ДОМЕНА] " << ex.formatErrorReport() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "\n[ОШИБКА] " << ex.what() << "\n";
    }
}

// Пункт 3: Создание заказа, расчёт маршрута/стоимости и применение лояльности
void handleCreateOrder(AppContext& ctx) {
    printSeparator("3. СОЗДАНИЕ ЗАКАЗА, РАСЧЁТ МАРШРУТА И ПРОГРАММА ЛОЯЛЬНОСТИ");
    std::cout << std::fixed << std::setprecision(2);

    if (ctx.cargos.empty()) {
        std::cout << "Нет доступных грузов. Сначала примите груз в пункте 2.\n";
        return;
    }

    std::cout << "Доступные грузы:\n";
    for (std::size_t i = 0; i < ctx.cargos.size(); ++i) {
        const Cargo& c = *ctx.cargos[i];
        std::cout << "  " << (i + 1) << ". " << c.cargoId() << " [" << describeCargoCategory(c) << "] "
                  << c.description() << " (" << c.dimensions().weightKg() << " кг, "
                  << c.declaredValue() << " у.е.)\n";
    }
    const int defaultCargoChoice = static_cast<int>(ctx.cargos.size());
    int cargoChoice = readIntOrDefault(
        "Выберите номер груза [" + std::to_string(defaultCargoChoice) + "]: ",
        defaultCargoChoice);
    if (cargoChoice < 1 || cargoChoice > static_cast<int>(ctx.cargos.size())) {
        cargoChoice = defaultCargoChoice;
    }
    const std::size_t cargoIdx = static_cast<std::size_t>(cargoChoice - 1);
    const Cargo& selectedCargo = *ctx.cargos[cargoIdx];

    const auto& routes = ctx.company.dispatchCenter().activeRoutes();
    std::cout << "\nДоступные маршруты:\n";
    for (std::size_t i = 0; i < routes.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << routes[i].routeCode() << " ("
                  << routes[i].origin().city() << " -> " << routes[i].destination().city()
                  << ", " << routes[i].calculateTotalDistanceKm() << " км)\n";
    }
    int routeChoice = readIntOrDefault("Выберите маршрут [1]: ", 1);
    if (routeChoice < 1 || routeChoice > static_cast<int>(routes.size())) {
        routeChoice = 1;
    }
    const Route& selectedRoute = routes[static_cast<std::size_t>(routeChoice - 1)];

    try {
        Vehicle* selectedVehicle = ctx.company.fleet().findAvailableVehicleForCargo(selectedCargo);

        RouteCostEstimator estimator;
        const double fuelPrice = ctx.company.fuelMetrics().fuelPricePerLiter();
        const double rawEstimate = estimator.estimateShipmentCost(
            selectedCargo, selectedRoute, *selectedVehicle, fuelPrice);
        const double breakEven = estimator.calculateBreakEvenPrice(rawEstimate * 0.72, 22.0);
        const double consolidation = ctx.logistician.optimizeCargoConsolidation(selectedCargo, *selectedVehicle);
        const double costPerKm = ctx.logistician.evaluateRouteCostEfficiency(
            selectedRoute, *selectedVehicle, fuelPrice);

        std::cout << "\n[Анализ логиста " << ctx.logistician.fullName() << "]\n"
                  << "  Подобранный транспорт: " << selectedVehicle->vehicleId()
                  << " (" << describeVehicleCategory(*selectedVehicle) << ")\n"
                  << "  Консолидация (загрузка): " << consolidation << "%\n"
                  << "  Прямая эффективность маршрута: " << costPerKm << " у.е./км\n"
                  << "  Расчётная стоимость до скидки: " << rawEstimate << " у.е. "
                  << "(точка безубыточности: " << breakEven << " у.е.)\n";

        if (routes.size() >= 2) {
            const std::size_t altIdx = (static_cast<std::size_t>(routeChoice - 1) == 0) ? 1 : 0;
            std::cout << "  Сравнение маршрутов (" << selectedRoute.routeCode() << " vs "
                      << routes[altIdx].routeCode() << "): "
                      << estimator.compareRoutes(selectedRoute, routes[altIdx],
                                                 selectedCargo, *selectedVehicle, fuelPrice)
                      << "\n";
        }

        std::cout << "\n[Лояльность клиента до заказа]\n"
                  << "  Уровень: " << ctx.mainCustomer.loyalty().tierName()
                  << " | Баллы: " << ctx.mainCustomer.loyalty().points()
                  << " | Скидка: " << ctx.mainCustomer.loyalty().discountPercent() << "%\n";

        const std::string orderId = "ORD-" + std::to_string(ctx.nextOrderSeq++);
        const ShipmentOrder order = ctx.company.createAndQuoteOrder(
            ctx.mainCustomer, selectedCargo, orderId, selectedRoute.routeCode(), *selectedVehicle);

        ctx.orders.push_back({order.orderId(), cargoIdx, selectedRoute.routeCode(),
                              selectedVehicle->vehicleId(), false});

        std::cout << "\n[Заказ успешно оформлен]\n"
                  << "  Номер заказа: " << order.orderId() << " | Статус: " << order.status() << "\n"
                  << "  Итоговая цена со скидкой лояльности: " << order.quotedPrice() << " у.е.\n"
                  << "  Новый статус лояльности: " << ctx.mainCustomer.loyalty().tierName()
                  << " (" << ctx.mainCustomer.loyalty().points() << " баллов, скидка "
                  << ctx.mainCustomer.loyalty().discountPercent() << "%)\n"
                  << "  Задолженность клиента: " << ctx.mainCustomer.balanceDue()
                  << " / " << ctx.mainCustomer.creditLimit() << " у.е.\n";
    } catch (const LogisticsException& ex) {
        std::cout << "\n[ОШИБКА ДОМЕНА] " << ex.formatErrorReport() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "\n[ОШИБКА] " << ex.what() << "\n";
    }
}

// Пункт 4: Выполнение рейса (назначение транспорта/водителя, погрузка, GPS-трекинг, доставка)
void handleExecuteShipment(AppContext& ctx) {
    printSeparator("4. ВЫПОЛНЕНИЕ РЕЙСА: НАЗНАЧЕНИЕ, ПОГРУЗКА, GPS-ТРЕКИНГ, ДОСТАВКА");
    std::cout << std::fixed << std::setprecision(2);

    std::vector<std::size_t> pendingIndices;
    for (std::size_t i = 0; i < ctx.orders.size(); ++i) {
        try {
            const ShipmentOrder& ord = ctx.company.schedule().findOrderById(ctx.orders[i].orderId);
            if (ord.status() == "CREATED") {
                pendingIndices.push_back(i);
            }
        } catch (const LogisticsException&) {
            // пропускаем, если не найден
        }
    }

    try {
        if (pendingIndices.empty()) {
            std::cout << "Нет заказов в статусе CREATED. Создаём новый экспресс-заказ для рейса...\n";
            const std::size_t cargoIdx = ctx.cargos.size() > 3 ? 3 : 0;
            Vehicle* autoVeh = ctx.company.fleet().findAvailableVehicleForCargo(*ctx.cargos[cargoIdx]);
            const std::string newOrderId = "ORD-" + std::to_string(ctx.nextOrderSeq++);
            ctx.company.createAndQuoteOrder(
                ctx.mainCustomer, *ctx.cargos[cargoIdx], newOrderId, "R23-MIN-GOM", *autoVeh);
            ctx.orders.push_back({newOrderId, cargoIdx, "R23-MIN-GOM", autoVeh->vehicleId(), false});
            pendingIndices.push_back(ctx.orders.size() - 1);
        }

        std::cout << "Заказы, готовые к отправке (статус CREATED):\n";
        for (std::size_t k = 0; k < pendingIndices.size(); ++k) {
            const OrderRecordMeta& meta = ctx.orders[pendingIndices[k]];
            std::cout << "  " << (k + 1) << ". " << meta.orderId
                      << " | Груз: " << ctx.cargos[meta.cargoIndex]->cargoId()
                      << " (" << ctx.cargos[meta.cargoIndex]->description() << ")"
                      << " | Маршрут: " << meta.routeCode
                      << " | Транспорт: " << meta.vehicleId << "\n";
        }
        int pick = readIntOrDefault("Выберите заказ для выполнения [1]: ", 1);
        if (pick < 1 || pick > static_cast<int>(pendingIndices.size())) {
            pick = 1;
        }
        OrderRecordMeta& meta = ctx.orders[pendingIndices[static_cast<std::size_t>(pick - 1)]];
        const Cargo& cargo = *ctx.cargos[meta.cargoIndex];
        Vehicle* vehicle = ctx.findVehiclePtr(meta.vehicleId);
        Driver& driver = ctx.selectDriverForVehicle(*vehicle, cargo);
        const Route& route = ctx.company.dispatchCenter().findRouteByCode(meta.routeCode);

        // Предрейсовый контроль топлива
        const double routeDistance = route.calculateTotalDistanceKm();
        const double neededFuel = vehicle->calculateFuelNeeded(routeDistance);
        if (vehicle->currentFuelLiters() < neededFuel + 15.0) {
            const double addLiters = vehicle->fuelCapacityLiters() - vehicle->currentFuelLiters();
            if (addLiters > 1.0) {
                vehicle->refuel(addLiters);
                std::cout << "  [Предрейсовая заправка] " << vehicle->vehicleId()
                          << " дозаправлен на " << addLiters << " л.\n";
            }
        }

        // Постановка на рампу и расчёт времени погрузки
        ctx.operationalDock1.assignVehicle(*vehicle);
        const double loadHours = ctx.operationalDock1.estimateLoadingHours(cargo.dimensions().weightKg());
        std::cout << "  [Рампа #" << ctx.operationalDock1.dockNumber() << "] Поставлен транспорт "
                  << vehicle->vehicleId() << ", расчётное время погрузки: " << loadHours << " ч.\n";
        ctx.operationalDock1.releaseDock();

        // Диспетчерское назначение маршрута
        ctx.dispatcher.assignRouteToDriver(driver, route, *vehicle, kCurrentYear);
        std::cout << "  [Диспетчер " << ctx.dispatcher.fullName() << "] Назначен водитель "
                  << driver.fullName() << " (маршрутов у диспетчера: "
                  << ctx.dispatcher.managedRoutesCount() << ").\n";

        // Полный цикл выполнения рейса в компании
        const double fuelUsed = ctx.company.executeShipmentWorkflow(
            meta.orderId, *vehicle, driver, cargo, ctx.cargoPolicy, meta.routeCode, kCurrentYear);

        // Учёт рабочего времени водителя по тахографу (блок до 4.5 ч)
        const double tripBlockHours = std::min(4.5, route.estimateDurationHours(
                                                        ctx.company.dispatchCenter().trafficMonitor()));
        if (driver.drivenHoursToday() + tripBlockHours > driver.maxDailyHours()) {
            driver.restResetHours();
            std::cout << "  [Тахограф] Выполнен межсменный отдых водителя, лимит часов обновлён.\n";
        }
        driver.logDrivingHours(tripBlockHours);
        driver.updateSafetyRating(4.95);

        // GPS-трекинг и журнал событий доставки
        if (ctx.gpsTracker.batteryPercent() < 20.0) {
            ctx.gpsTracker = GPSTracker("GPS-TRK-001", route.origin().coordinates(), 100.0);
            std::cout << "  [GPS] Трекер заряжен на базе перед рейсом (100%).\n";
        }
        ctx.gpsTracker.updateTelemetry(route.origin().coordinates(), 0.0);
        ctx.shipmentTracker.recordEvent(TrackingEvent(
            "EVT-" + std::to_string(ctx.nextEventSeq++), meta.orderId,
            route.origin().city(), 0.0, "Departed from terminal",
            route.origin().coordinates()));

        for (const Waypoint& wp : route.waypoints()) {
            ctx.gpsTracker.updateTelemetry(wp.address().coordinates(), 82.0);
            ctx.gpsTracker.consumeBattery(1.5);
            const double pct = ctx.shipmentTracker.updateProgressFromGPS(ctx.gpsTracker, route);
            ctx.shipmentTracker.recordEvent(TrackingEvent(
                "EVT-" + std::to_string(ctx.nextEventSeq++), meta.orderId,
                wp.name(), wp.plannedArrivalHour(),
                "Passed checkpoint (" + std::to_string(static_cast<int>(pct)) + "%)",
                wp.address().coordinates()));
        }

        ctx.gpsTracker.updateTelemetry(route.destination().coordinates(), 0.0);
        const double finalProgress = ctx.shipmentTracker.updateProgressFromGPS(ctx.gpsTracker, route);
        const double arrivalHour = route.estimateDurationHours(ctx.company.dispatchCenter().trafficMonitor());
        ctx.shipmentTracker.recordEvent(TrackingEvent(
            "EVT-" + std::to_string(ctx.nextEventSeq++), meta.orderId,
            route.destination().city(), arrivalHour, "Delivered to consignee",
            route.destination().coordinates()));

        const ShipmentOrder& completedOrder = ctx.company.schedule().findOrderById(meta.orderId);
        std::cout << "\n[РЕЙС УСПЕШНО ЗАВЕРШЁН]\n"
                  << "  Заказ: " << completedOrder.orderId()
                  << " | Статус: " << completedOrder.status() << "\n"
                  << "  Пройдено: " << routeDistance << " км | Израсходовано топлива: "
                  << fuelUsed << " л | Одометр: " << vehicle->odometerKm() << " км\n"
                  << "  GPS-прогресс: " << finalProgress << "% | Заряд трекера: "
                  << ctx.gpsTracker.batteryPercent() << "% | Превышение 90 км/ч: "
                  << (ctx.gpsTracker.isSpeeding(90.0) ? "Да" : "Нет") << "\n"
                  << "  Доставка подтверждена трекером: "
                  << (ctx.shipmentTracker.hasDeliveryCompleted(meta.orderId) ? "ДА" : "НЕТ") << "\n"
                  << "  Уведомлений в диспетчерском центре: "
                  << ctx.company.dispatchCenter().notificationService().queue().size() << "\n";

        std::cout << "\n  Журнал трекинга заказа " << meta.orderId << ":\n";
        for (const TrackingEvent& ev : ctx.shipmentTracker.getOrderTimeline(meta.orderId)) {
            std::cout << "    * " << ev.formatEventLog() << "\n";
        }
    } catch (const LogisticsException& ex) {
        std::cout << "\n[ОШИБКА ДОМЕНА] " << ex.formatErrorReport() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "\n[ОШИБКА] " << ex.what() << "\n";
    }
}

// Пункт 5: Выставление и оплата счёта клиента + начисление зарплаты персоналу
void handleBillingAndPayroll(AppContext& ctx) {
    printSeparator("5. ОПЛАТА СЧЁТА КЛИЕНТА И НАЧИСЛЕНИЕ ЗАРПЛАТЫ ПЕРСОНАЛУ");
    std::cout << std::fixed << std::setprecision(2);

    try {
        std::vector<std::size_t> unsettledIndices;
        for (std::size_t i = 0; i < ctx.orders.size(); ++i) {
            if (!ctx.orders[i].settled) {
                unsettledIndices.push_back(i);
            }
        }

        if (unsettledIndices.empty()) {
            std::cout << "Все текущие заказы уже оплачены.\n";
        } else {
            std::cout << "Неоплаченные заказы:\n";
            for (std::size_t k = 0; k < unsettledIndices.size(); ++k) {
                const OrderRecordMeta& meta = ctx.orders[unsettledIndices[k]];
                const ShipmentOrder& ord = ctx.company.schedule().findOrderById(meta.orderId);
                std::cout << "  " << (k + 1) << ". " << ord.orderId()
                          << " | Статус: " << ord.status()
                          << " | Сумма без НДС: " << ord.quotedPrice() << " у.е.\n";
            }
            int pick = readIntOrDefault("Выберите заказ для выставления счёта [1]: ", 1);
            if (pick < 1 || pick > static_cast<int>(unsettledIndices.size())) {
                pick = 1;
            }
            OrderRecordMeta& meta = ctx.orders[unsettledIndices[static_cast<std::size_t>(pick - 1)]];

            const std::string invNum = "INV-2026-" + std::to_string(ctx.nextInvoiceSeq);
            const std::string payId = "PAY-2026-" + std::to_string(ctx.nextInvoiceSeq++);

            const Invoice inv = ctx.company.settleOrderInvoice(
                meta.orderId, invNum, payId, ctx.mainCustomer);
            meta.settled = true;

            std::cout << "\n[Счёт выставлен и оплачен]\n"
                      << "  Счёт: " << inv.invoiceNumber() << " (заказ " << inv.orderId() << ")\n"
                      << "  База: " << inv.subtotal() << " у.е. + НДС ("
                      << ctx.company.taxCalculator().vatRatePercent() << "%): "
                      << inv.taxAmount() << " у.е. = ИТОГО: " << inv.calculateTotalDue() << " у.е.\n"
                      << "  Статус оплаты: " << (inv.isPaid() ? "ОПЛАЧЕН" : "Ожидает") << "\n"
                      << "  Остаток долга клиента: " << ctx.mainCustomer.balanceDue() << " у.е.\n"
                      << "  Баланс компании: " << ctx.company.finance().companyBalance()
                      << " у.е. (коэф. резерва: " << ctx.company.finance().calculateReserveRatio() << ")\n";
        }

        const std::string runPay = readStringOrDefault("\nВыполнить расчёт и выплату зарплаты? (y/n) [y]: ", "y");
        if (runPay == "y" || runPay == "Y" || runPay == "д" || runPay == "Д") {
            std::cout << "\n[Ведомость заработной платы — отдел "
                      << ctx.company.payrollManager().departmentCode() << "]\n";
            for (const Employee* emp : ctx.staffPtrs) {
                const double gross = emp->calculateMonthlySalary();
                const double net = ctx.company.payrollManager().calculateNetSalary(*emp);
                std::cout << "  - " << emp->fullName() << " (" << emp->role() << "): "
                          << "брутто " << gross << " у.е., бонус стажа " << emp->calculateExperienceBonus()
                          << " у.е., к выдаче (нетто) " << net << " у.е.\n";
            }
            std::cout << "  Оценка годового ФОТ: "
                      << ctx.company.payrollManager().estimateAnnualPayroll(ctx.staffPtrs) << " у.е.\n";

            const double paidNow = ctx.company.runMonthlyPayroll(ctx.staffPtrs);
            std::cout << "  Выплачено за текущий месяц: " << paidNow << " у.е.\n"
                      << "  Выплачено с начала года (YTD): "
                      << ctx.company.payrollManager().totalPaidYtd() << " у.е.\n"
                      << "  Баланс компании после выплаты ФОТ: "
                      << ctx.company.finance().companyBalance() << " у.е.\n";
        }
    } catch (const LogisticsException& ex) {
        std::cout << "\n[ОШИБКА ДОМЕНА] " << ex.formatErrorReport() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "\n[ОШИБКА] " << ex.what() << "\n";
    }
}

// Пункт 6: Техобслуживание транспорта механиком и списание запчастей
void handleMaintenance(AppContext& ctx) {
    printSeparator("6. ТЕХОБСЛУЖИВАНИЕ ТРАНСПОРТА МЕХАНИКОМ И СПИСАНИЕ ЗАПЧАСТЕЙ");
    std::cout << std::fixed << std::setprecision(2);

    const auto& vehicles = ctx.company.fleet().vehicles();
    std::cout << "Транспортные средства автопарка:\n";
    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        const Vehicle* v = vehicles[i];
        std::cout << "  " << (i + 1) << ". " << v->vehicleId() << " (" << describeVehicleCategory(*v)
                  << ") | Пробег: " << v->odometerKm() << " км | Последнее ТО: "
                  << v->lastServiceOdometerKm() << " км | Допуск механика: "
                  << (ctx.mechanic.inspectVehicle(*v) ? "Исправен" : "Требуется ТО") << "\n";
    }
    int vehPick = readIntOrDefault("Выберите транспорт для ТО [1]: ", 1);
    if (vehPick < 1 || vehPick > static_cast<int>(vehicles.size())) {
        vehPick = 1;
    }
    Vehicle* selectedVehicle = vehicles[static_cast<std::size_t>(vehPick - 1)];

    std::cout << "\nЗапчасти на складе:\n";
    for (std::size_t i = 0; i < ctx.spareParts.size(); ++i) {
        const SparePart& sp = ctx.spareParts[i];
        std::cout << "  " << (i + 1) << ". " << sp.partNumber() << " — " << sp.partName()
                  << " (" << sp.unitCost() << " у.е., остаток " << sp.stockQuantity() << " шт.)\n";
    }
    int partPick = readIntOrDefault("Выберите запчасть [1]: ", 1);
    if (partPick < 1 || partPick > static_cast<int>(ctx.spareParts.size())) {
        partPick = 1;
    }
    SparePart& selectedPart = ctx.spareParts[static_cast<std::size_t>(partPick - 1)];

    const int qty = readIntOrDefault("Количество списываемых запчастей [2]: ", 2);
    const double laborHours = readDoubleOrDefault("Трудоёмкость работ, ч [4.0]: ", 4.0);

    try {
        const std::string recId = "MNT-" + std::to_string(ctx.nextMaintSeq);
        MaintenanceRecord record(recId, selectedVehicle->vehicleId(),
                                 "Плановое ТО и диагностика", selectedVehicle->odometerKm());
        record.addSparePartUsage(selectedPart, qty);
        selectedVehicle->sendToMaintenance();
        const double totalCost = record.executeService(ctx.mechanic, *selectedVehicle, laborHours);
        ++ctx.nextMaintSeq;
        ctx.company.finance().withdrawExpense(totalCost);

        std::cout << "\n[ТО УСПЕШНО ЗАВЕРШЕНО]\n"
                  << "  Акт ТО: " << record.recordId() << " | Механик: " << ctx.mechanic.fullName()
                  << " (разряд " << ctx.mechanic.certificationGrade()
                  << ", выполнено ремонтов: " << ctx.mechanic.completedRepairsCount() << ")\n"
                  << "  Стоимость запчастей: " << record.partsCost() << " у.е.\n"
                  << "  Стоимость работ: " << record.laborCost() << " у.е.\n"
                  << "  Итого списано со счёта: " << totalCost << " у.е.\n"
                  << "  Остаток запчасти " << selectedPart.partNumber() << ": "
                  << selectedPart.stockQuantity() << " шт.\n"
                  << "  Статус ТС " << selectedVehicle->vehicleId() << ": "
                  << (selectedVehicle->inMaintenance() ? "В ремонте" : "Возвращён в строй")
                  << " (отметка ТО: " << selectedVehicle->lastServiceOdometerKm() << " км)\n";
    } catch (const LogisticsException& ex) {
        std::cout << "\n[ОШИБКА ДОМЕНА] " << ex.formatErrorReport() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "\n[ОШИБКА] " << ex.what() << "\n";
    }
}

// Пункт 7: Служба поддержки: отзыв клиента, претензия по повреждению и уведомления
void handleCustomerSupport(AppContext& ctx) {
    printSeparator("7. СЛУЖБА ПОДДЕРЖКИ: ОТЗЫВЫ, ПРЕТЕНЗИИ И УВЕДОМЛЕНИЯ");
    std::cout << std::fixed << std::setprecision(2);

    try {
        const std::string targetOrderId = ctx.orders.empty() ? "ORD-1001" : ctx.orders.back().orderId;
        const ShipmentOrder& order = ctx.company.schedule().findOrderById(targetOrderId);

        // 1. Отзыв клиента
        const int rating = readIntOrDefault("Оценка клиента по заказу " + targetOrderId + " (1..5) [5]: ", 5);
        const std::string comment = readStringOrDefault(
            "Комментарий клиента [Оперативная доставка и сохранность груза]: ",
            "Оперативная доставка и сохранность груза");

        const std::string fbId = "FB-" + std::to_string(ctx.nextFeedbackSeq++);
        CustomerFeedback feedback(fbId, ctx.mainCustomer.customerId(), targetOrderId, rating, comment);
        ctx.company.supportDesk().submitFeedback(feedback);

        std::cout << "\n[Отзыв зарегистрирован]\n"
                  << "  ID: " << feedback.feedbackId()
                  << " | Тональность: " << (feedback.isPositive() ? "Положительный" : "Требует внимания")
                  << " | Влияние на индекс удовлетворённости: " << feedback.calculateSatisfactionImpact() << "\n"
                  << "  Средний рейтинг службы поддержки: "
                  << ctx.company.supportDesk().calculateAverageRating() << " / 5.00\n";

        // 2. Претензия по повреждению упаковки/груза и расчёт страховой выплаты
        const std::string fileClaimAns = readStringOrDefault(
            "\nОформить демонстрационную претензию по повреждению? (y/n) [y]: ", "y");
        if (fileClaimAns == "y" || fileClaimAns == "Y" || fileClaimAns == "д" || fileClaimAns == "Д") {
            const Cargo& sampleCargo = *ctx.cargos[0];
            const double claimedAmount = readDoubleOrDefault(
                "Заявленная сумма ущерба, у.е. [4500]: ", 4500.0);
            const double damageRatio = readDoubleOrDefault(
                "Доля повреждения (0.01..1.0) [0.10]: ", 0.10);

            const std::string claimId = "CLM-" + std::to_string(ctx.nextClaimSeq++);
            DamageClaim claim(claimId, targetOrderId, sampleCargo.cargoId(), claimedAmount);
            const double evaluated = ctx.company.supportDesk().fileDamageClaim(
                claim, sampleCargo, damageRatio);
            const double insurancePayout = ctx.cargoPolicy.calculateClaimPayout(evaluated, kCurrentYear);

            std::cout << "  Претензия " << claimId << " по грузу " << sampleCargo.cargoId()
                      << " оценена в " << evaluated << " у.е.\n"
                      << "  Компенсация по страховому полису " << ctx.cargoPolicy.policyNumber()
                      << ": " << insurancePayout << " у.е.\n";
        }

        // 3. Очередь уведомлений и эскалация
        ctx.notifier.enqueueOrderAlert(
            order, "Обновление по заказу " + targetOrderId + ": обращение обработано поддержкой", 3);
        Notification priorityNote("NTF-ESC-1", ctx.mainCustomer.customerId(), "SMS",
                                  "Контроль SLA по заказу " + targetOrderId, 3);
        priorityNote.escalatePriority();
        priorityNote.dispatchNotification();

        const int sentNow = ctx.notifier.processQueue();
        const int resolvedCount = ctx.company.supportDesk().resolveAllFeedbacks();

        std::cout << "\n[Центр уведомлений и закрытие обращений]\n"
                  << "  Приоритетное уведомление: " << priorityNote.formatSummary() << "\n"
                  << "  Отправлено из очереди " << ctx.notifier.serviceName() << ": " << sentNow
                  << " (всего отправлено: " << ctx.notifier.sentCount()
                  << ", в ожидании: " << ctx.notifier.countPendingNotifications() << ")\n"
                  << "  Закрыто отзывов в поддержке: " << resolvedCount
                  << " | Открытых тикетов осталось: " << ctx.company.supportDesk().openTicketsCount() << "\n";
    } catch (const LogisticsException& ex) {
        std::cout << "\n[ОШИБКА ДОМЕНА] " << ex.formatErrorReport() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "\n[ОШИБКА] " << ex.what() << "\n";
    }
}

// Пункт 8: Демонстрация обработки всех исключений предметной области
void handleExceptionsDemo(AppContext& ctx) {
    printSeparator("8. ДЕМОНСТРАЦИЯ ОБРАБОТКИ ИСКЛЮЧЕНИЙ ПРЕДМЕТНОЙ ОБЛАСТИ");

    int caughtCount = 0;
    auto runScenario = [&caughtCount](const std::string& label, const auto& action) {
        std::cout << "  [" << label << "]\n";
        try {
            action();
            std::cout << "    (Предупреждение: исключение не возникло)\n";
        } catch (const LogisticsException& ex) {
            ++caughtCount;
            std::cout << "    Поймано -> " << ex.formatErrorReport() << "\n";
        } catch (const std::exception& ex) {
            std::cout << "    Поймано std::exception -> " << ex.what() << "\n";
        }
    };

    // 1. CargoOverloadException
    runScenario("1. Перегруз транспорта (CargoOverloadException)", []() {
        DeliveryVan testVan("VAN-TEST", "TT 0001-7", 1500.0, 90.0, 11.0, 14.0);
        Cargo heavyCargo("CRG-HEAVY", "Стальные балки",
                         CargoDimensions(150.0, 100.0, 100.0, 3500.0), 12000.0);
        testVan.loadCargo(heavyCargo);
    });

    // 2. TemperatureViolationException
    runScenario("2. Нарушение температурного режима (TemperatureViolationException)", []() {
        RefrigeratedTruck testReefer("REF-TEST", "TT 0002-7", 12000.0, 500.0, 26.0, 10.0, -20.0, 12.0, true);
        PerishableCargo frozenFish("CRG-FISH", "Замороженная рыба",
                                   CargoDimensions(100.0, 80.0, 80.0, 500.0), 9000.0, -18.0, -10.0, 36.0);
        testReefer.loadCargo(frozenFish);
    });

    // 3. HazardousMaterialViolationException
    runScenario("3. Нарушение правил ADR (HazardousMaterialViolationException)", []() {
        Truck nonAdrTruck("TRK-NOADR", "TT 0003-7", 18000.0, 700.0, 30.0, 3, true, false);
        HazardousCargo acid("CRG-ADR", "Концентрированная кислота",
                            CargoDimensions(100.0, 100.0, 100.0, 800.0), 15000.0, 8, "UN1830", false, true);
        nonAdrTruck.loadCargo(acid);
    });

    // 4. DriverLicenseExpiredException
    runScenario("4. Просроченные водительские права (DriverLicenseExpiredException)", [&ctx]() {
        Driver expiredDriver("DRV-OLD", "Иван Тестов", 2000.0, 4,
                             DriverLicense("BY-CE-00001", "CE", 2012, 2022, false, 0));
        expiredDriver.assignVehicle(ctx.mainTruck, kCurrentYear);
    });

    // 5. InsuranceExpiredException
    runScenario("5. Просроченный страховой полис (InsuranceExpiredException)", []() {
        InsurancePolicy expiredPolicy("POL-OLD-2023", "CUST-001", 100000.0, 1500.0, 2023, true);
        expiredPolicy.validateActiveInYear(kCurrentYear);
    });

    // 6. RouteUnavailableException
    runScenario("6. Закрытый маршрут (RouteUnavailableException)", [&ctx]() {
        Route closedRoute("M4-CLOSED", ctx.minskHq, ctx.gomelAddr, 280.0, 15.0, true);
        closedRoute.closeRoute();
        TrafficMonitor monitor;
        (void)closedRoute.estimateDurationHours(monitor);
    });

    // 7. VehicleNotFoundException
    runScenario("7. Отсутствующий транспорт в автопарке (VehicleNotFoundException)", [&ctx]() {
        (void)ctx.company.fleet().findVehicleById("TRK-UNKNOWN-999");
    });

    // 8. WarehouseCapacityException
    runScenario("8. Переполнение стеллажа склада (WarehouseCapacityException)", []() {
        StorageRack tinyRack("RACK-TINY", 5000.0, 1);
        Cargo box1("CRG-B1", "Коробка 1", CargoDimensions(60.0, 60.0, 60.0, 100.0), 500.0);
        Cargo box2("CRG-B2", "Коробка 2", CargoDimensions(60.0, 60.0, 60.0, 100.0), 500.0);
        tinyRack.placeCargo(box1);
        tinyRack.placeCargo(box2);
    });

    // 9. CustomsClearanceException
    runScenario("9. Ошибка таможенного оформления (CustomsClearanceException)", [&ctx]() {
        Cargo domesticCargo("CRG-DOM", "Оборудование", CargoDimensions(80.0, 80.0, 80.0, 200.0), 4000.0);
        CustomsDeclaration badDecl("DECL-BAD", "CRG-DOM", "Belarus", "Belarus", "847130", 5.0);
        (void)badDecl.clearCustoms(ctx.minskHq, ctx.gomelAddr, domesticCargo);
    });

    // 10. MaintenanceRequiredException
    runScenario("10. Выезд на неисправном транспорте (MaintenanceRequiredException)", []() {
        Truck brokenTruck("TRK-BROKEN", "TT 0004-7", 18000.0, 600.0, 30.0);
        brokenTruck.sendToMaintenance();
        (void)brokenTruck.driveDistance(120.0);
    });

    // 11. OrderStatusException
    runScenario("11. Недопустимый переход статуса заказа (OrderStatusException)", [&ctx]() {
        ShipmentOrder ord("ORD-ERR", "CUST-001", "CRG-101", ctx.minskHq, ctx.moscowAddr, 1800.0);
        ord.transitionStatus("DELIVERED");
    });

    // 12. InsufficientBudgetException
    runScenario("12. Превышение кредитного лимита (InsufficientBudgetException)", [&ctx]() {
        Customer smallClient("CUST-SM", "ИП Малый", "small@test.by", ctx.customerAddr, 1000.0);
        smallClient.chargeAccount(2500.0);
    });

    // 13. InvalidLogisticsDataException
    runScenario("13. Некорректные геокоординаты (InvalidLogisticsDataException)", []() {
        GeoCoordinate badCoord(125.5, 27.55, 100.0, "BY-HM");
        (void)badCoord.latitude();
    });

    std::cout << "\nИтого успешно перехвачено и обработано доменных исключений: "
              << caughtCount << " / 13.\n";
}

// Пункт 9: Итоговый аналитический отчёт компании (прибыль, топливо, CO2, SLA)
void handleAnalyticsReport(const AppContext& ctx) {
    printSeparator("9. ИТОГОВЫЙ АНАЛИТИЧЕСКИЙ ОТЧЁТ КОМПАНИИ");
    std::cout << std::fixed << std::setprecision(2);

    try {
        std::cout << ctx.company.generateExecutiveReport() << "\n";

        const ProfitAnalyzer& pa = ctx.company.profitAnalyzer();
        const TaxCalculator& tc = ctx.company.taxCalculator();
        const FuelEfficiencyMetrics& fm = ctx.company.fuelMetrics();
        const FleetPerformanceReport& pr = ctx.company.performanceReport();
        const FinanceAccount& fin = ctx.company.finance();

        std::cout << "\n[ДЕТАЛЬНАЯ ФИНАНСОВАЯ СВОДКА (" << pa.periodLabel() << ")]\n"
                  << "  Выручка: " << pa.revenueTotal()
                  << " у.е. | Топливо: " << pa.fuelExpenseTotal()
                  << " у.е. | ТО: " << pa.maintenanceExpenseTotal()
                  << " у.е. | ФОТ: " << pa.payrollExpenseTotal() << " у.е.\n"
                  << "  Налоги (" << tc.jurisdiction() << "): НДС " << tc.vatRatePercent()
                  << "%, налог на прибыль " << tc.corporateTaxRatePercent() << "%\n"
                  << "  Чистая прибыль: " << pa.calculateNetProfit(tc)
                  << " у.е. | Рентабельность: " << pa.calculateProfitMarginPercent() << "%\n"
                  << "  Денежный баланс: " << fin.companyBalance()
                  << " у.е. (доходы: " << fin.totalRevenue()
                  << ", расходы: " << fin.totalExpenses()
                  << ", коэф. резерва: " << fin.calculateReserveRatio() << ")\n";

        std::cout << "\n[ТОПЛИВНАЯ ЭФФЕКТИВНОСТЬ И ЭКОЛОГИЯ (" << fm.reportId() << ")]\n"
                  << "  Суммарный пробег по выполненным рейсам: " << fm.totalDistanceKm() << " км\n"
                  << "  Суммарный расход топлива: " << fm.totalFuelLiters() << " л"
                  << " (средний: " << fm.calculateAverageLitersPer100Km() << " л/100 км)\n"
                  << "  Затраты на топливо: " << fm.calculateFuelCostTotal() << " у.е.\n"
                  << "  Углеродный след (CO2): " << fm.calculateCarbonFootprintKg() << " кг\n";

        std::cout << "\n[SLA И ПРОИЗВОДИТЕЛЬНОСТЬ АВТОПАРКА (" << pr.reportPeriod() << ")]\n"
                  << "  Выполнено заказов: " << pr.completedOrders()
                  << " (в срок: " << pr.onTimeOrders() << ")\n"
                  << "  Показатель доставки в срок (OTD): " << pr.calculateOnTimeRatePercent() << "%\n"
                  << "  Соответствие SLA (>= 90%): " << (pr.isMeetingSla(90.0) ? "ДА" : "НЕТ") << "\n"
                  << "  Средняя загрузка транспорта: " << pr.averageLoadFactorPercent() << "%\n"
                  << "  Средняя выручка на заказ: " << pr.calculateRevenuePerOrder() << " у.е.\n"
                  << "  Средний рейтинг поддержки: "
                  << ctx.company.supportDesk().calculateAverageRating()
                  << " / 5.00 (претензий: " << ctx.company.supportDesk().claims().size() << ")\n";
    } catch (const LogisticsException& ex) {
        std::cout << "\n[ОШИБКА ДОМЕНА] " << ex.formatErrorReport() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "\n[ОШИБКА] " << ex.what() << "\n";
    }
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        AppContext ctx;
        std::cout << "Добро пожаловать в систему управления логистикой «"
                  << ctx.company.companyName() << "»!\n"
                  << "Демонстрационные данные успешно загружены (автопарк, склад, маршруты, персонал).\n";

        bool running = true;
        while (running) {
            printMenu();
            std::string choiceLine;
            if (!readLineRaw("Выберите пункт меню (0-9): ", choiceLine)) {
                std::cout << "\nДостигнут конец входного потока (EOF). Завершение работы.\n";
                break;
            }
            if (choiceLine.empty()) {
                continue;
            }

            int choice = -1;
            try {
                std::size_t idx = 0;
                choice = std::stoi(choiceLine, &idx);
                if (idx != choiceLine.size()) {
                    choice = -1;
                }
            } catch (const std::exception&) {
                choice = -1;
            }

            switch (choice) {
                case 1:
                    handleViewOverview(ctx);
                    break;
                case 2:
                    handleReceiveCargoAndCustoms(ctx);
                    break;
                case 3:
                    handleCreateOrder(ctx);
                    break;
                case 4:
                    handleExecuteShipment(ctx);
                    break;
                case 5:
                    handleBillingAndPayroll(ctx);
                    break;
                case 6:
                    handleMaintenance(ctx);
                    break;
                case 7:
                    handleCustomerSupport(ctx);
                    break;
                case 8:
                    handleExceptionsDemo(ctx);
                    break;
                case 9:
                    handleAnalyticsReport(ctx);
                    break;
                case 0:
                    std::cout << "\nЗавершение работы системы «" << ctx.company.companyName()
                              << "». До свидания!\n";
                    running = false;
                    break;
                default:
                    std::cout << "Неизвестный пункт меню: «" << choiceLine
                              << "». Введите число от 0 до 9.\n";
                    break;
            }
        }
    } catch (const LogisticsException& ex) {
        std::cerr << "\n[КРИТИЧЕСКАЯ ОШИБКА ДОМЕНА] " << ex.formatErrorReport() << "\n";
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "\n[КРИТИЧЕСКАЯ ОШИБКА] " << ex.what() << "\n";
        return 1;
    }

#ifdef _WIN32
    if (_isatty(_fileno(stdin))) {
        std::cout << "\nНажмите Enter для выхода...";
        std::string dummy;
        std::getline(std::cin, dummy);
    }
#endif

    return 0;
}

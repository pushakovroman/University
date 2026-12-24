# Лабораторная работа №3. Крупный объектно-ориентированный проект
## Предметная область: «Информационная система управления транспортом и логистикой» (Transport & Logistics Management System)

- **Курс:** Проектирование программного обеспечения интеллектуальных систем (ППОИС, 2 курс, 3 семестр)
- **Студент:** Пушаков Роман Дмитриевич
- **Вариант:** «Транспорт и логистика» (Transport and Logistics)
- **Язык разработки:** C++ (стандарт C++17)

---

## 1. Введение и концепция предметной области

Предметная область **«Транспорт и логистика»** представляет собой комплексную автоматизированную информационную систему управления международными и внутренними грузоперевозками, автопарком, складскими терминалами, персоналом, клиентскими заказами, страхованием, финансовым учётом и эксплуатационной аналитикой транспортно-логистической компании.

Система спроектирована с соблюдением принципов чистого объектно-ориентированного проектирования и разделена на **10 функциональных модулей** (`include/*.h` + `src/*.cpp`):

1. **География, маршрутизация и телеметрия (`GeoAndRouting`)**: географические координаты с расчётом расстояний по формуле гаверсинусов и азимута, почтовые адреса с определением международных направлений, промежуточные контрольные точки (с контролем задержек и таможенных границ), монитор дорожной обстановки, маршруты с весовыми дорожными сборами и GPS-трекеры с учётом расхода заряда и превышения скорости.
2. **Грузы и таможенное оформление (`CargoAndCustoms`)**: физические габариты и объёмный вес груза, полиморфная иерархия грузов (базовый `Cargo`, хрупкий `FragileCargo`, скоропортящийся `PerishableCargo`, опасный ADR `HazardousCargo`, экспресс-груз `ExpressCargo`) и экспортно-импортные таможенные декларации `CustomsDeclaration` с валидацией кода ТН ВЭД и ДОПОГ.
3. **Автопарк и транспортные средства (`FleetAndVehicles`)**: полиморфная иерархия транспорта (базовый `Vehicle`, магистральный тягач `Truck`, городской фургон `DeliveryVan`, авторефрижератор `RefrigeratedTruck`), сцепные полуприцепы `Trailer` и реестр автопарка `Fleet` с автоматическим подбором подходящего ТС под характеристики груза.
4. **Складская логистика (`Warehousing`)**: грузовые стеллажи `StorageRack`, специализированные зоны хранения `StorageZone` (с температурным режимом и ADR-сертификацией), погрузочные рампы `LoadingDock`, инвентарные учётные записи `InventoryRecord` и распределительный складской терминал `Warehouse`.
5. **Персонал и техническое обслуживание (`StaffAndMaintenance`)**: водительские удостоверения `DriverLicense` (категории, срок действия, допуск ADR, штрафные баллы), полиморфная иерархия сотрудников (`Employee` $\to$ `Driver`, `Dispatcher`, `Logistician`, `Mechanic`), склад запчастей `SparePart` и акты технического обслуживания `MaintenanceRecord`.
6. **Клиенты, заказы и трекинг отправлений (`CustomersAndOrders`)**: многоуровневая программа лояльности `LoyaltyProgram` (Bronze, Silver, Gold, Platinum), корпоративные клиенты `Customer` с кредитным лимитом, заказы на перевозку `ShipmentOrder` со строгой машиной состояний, суточное расписание `DeliverySchedule`, события трекинга `TrackingEvent` и трекер доставки `ShipmentTracker`.
7. **Клиентский сервис и коммуникации (`CustomerServiceAndComms`)**: приоритетные уведомления `Notification`, служба очередей оповещений `NotificationService` (SMS/Email), отзывы клиентов `CustomerFeedback`, претензии по повреждению грузов `DamageClaim` и круглосуточная служба поддержки `CustomerSupportDesk`.
8. **Финансы, страхование и расчёт ФОТ (`FinanceAndInsurance`)**: страховые полисы `InsurancePolicy`, счета на оплату `Invoice`, платежи `Payment`, налоговый калькулятор `TaxCalculator` (НДС и налог на прибыль), менеджер расчёта зарплат `PayrollManager`, расчётный счёт компании `FinanceAccount` с неснижаемым резервом и анализатор прибыльности `ProfitAnalyzer`.
9. **Аналитика, диспетчеризация и фасад компании (`AnalyticsAndCompany`)**: метрики топливной эффективности и углеродного следа `FuelEfficiencyMetrics`, отчёт производительности и SLA автопарка `FleetPerformanceReport`, калькулятор стоимости и сравнения маршрутов `RouteCostEstimator`, диспетчерский центр `DispatchCenter` и главный фасад системы `LogisticsCompany`.
10. **Иерархия собственных исключений (`LogisticsExceptions`)**: базовый класс `LogisticsException` (`#2000`) и 13 специализированных классов предметных ошибок (`#2001`–`#2013`), расширяющих `std::runtime_error` и формирующих унифицированный диагностический отчёт.

---

## 2. Архитектурные диаграммы (Mermaid)

### 2.1. Граф зависимостей модулей по директивам `#include`

Диаграмма отражает строго фактические директивы `#include "..."` между всеми 10 заголовочными файлами (`include/*.h`). Архитектура представляет собой направленный ациклический граф (DAG) без циклических зависимостей, где базовый модуль `LogisticsExceptions` подключается всеми 9 доменными модулями, а фасадный модуль `AnalyticsAndCompany` агрегирует все остальные модули.

```mermaid
flowchart TD
    CMP["AnalyticsAndCompany.h (Фасад и аналитика)"]
    FIN["FinanceAndInsurance.h (Финансы и страхование)"]
    CRM["CustomerServiceAndComms.h (Поддержка и уведомления)"]
    ORD["CustomersAndOrders.h (Клиенты, заказы и трекинг)"]
    STF["StaffAndMaintenance.h (Персонал и ТО)"]
    WH["Warehousing.h (Складская логистика)"]
    FLT["FleetAndVehicles.h (Автопарк и ТС)"]
    CRG["CargoAndCustoms.h (Грузы и таможня)"]
    GEO["GeoAndRouting.h (География и маршруты)"]
    EXC["LogisticsExceptions.h (14 классов исключений)"]

    CMP --> FIN
    CMP --> CRM
    CMP --> ORD
    CMP --> STF
    CMP --> WH
    CMP --> FLT
    CMP --> CRG
    CMP --> GEO
    CMP -.-> EXC

    FIN --> ORD
    FIN --> STF
    FIN --> FLT
    FIN --> CRG
    FIN -.-> EXC

    CRM --> ORD
    CRM --> CRG
    CRM -.-> EXC

    ORD --> FLT
    ORD --> CRG
    ORD --> GEO
    ORD -.-> EXC

    STF --> FLT
    STF --> CRG
    STF --> GEO
    STF -.-> EXC

    WH --> FLT
    WH --> CRG
    WH --> GEO
    WH -.-> EXC

    FLT --> CRG
    FLT --> GEO
    FLT -.-> EXC

    CRG --> GEO
    CRG -.-> EXC

    GEO -.-> EXC
```

### 2.2. Иерархия классов грузов (`Cargo`)

```mermaid
classDiagram
    class Cargo {
        -string cargoId_
        -string description_
        -CargoDimensions dimensions_
        -double declaredValue_
        -int priorityLevel_
        -bool isInsured_
        +calculateHandlingFee() double
        +requiresSpecialTransport() bool
        +assessRiskScore() double
        +markInsured() void
    }
    class FragileCargo {
        -double maxGForce_
        -bool shockSensorInstalled_
        -string packagingType_
        -int fragilityGrade_
        +calculateHandlingFee() double
        +requiresSpecialTransport() bool
        +verifyPackagingSafety(double) bool
        +installShockSensor() void
    }
    class PerishableCargo {
        -double minTempC_
        -double maxTempC_
        -double shelfLifeHours_
        -double elapsedHours_
        +calculateHandlingFee() double
        +requiresSpecialTransport() bool
        +checkTemperatureCompliance(double) void
        +advanceTransitTime(double) double
    }
    class HazardousCargo {
        -int hazardClass_
        -string unCode_
        -bool requiresEscort_
        -bool adrCertificateValid_
        +calculateHandlingFee() double
        +requiresSpecialTransport() bool
        +validateAdrCompliance() void
        +calculateHazardSurcharge(double) double
    }
    class ExpressCargo {
        -double maxDeliveryHours_
        -string expressTier_
        -bool guaranteedSlot_
        -double penaltyPerLateHour_
        +calculateHandlingFee() double
        +requiresSpecialTransport() bool
        +calculateLatePenalty(double) double
        +canMeetDeadline(double) bool
    }

    Cargo <|-- FragileCargo
    Cargo <|-- PerishableCargo
    Cargo <|-- HazardousCargo
    Cargo <|-- ExpressCargo
```

### 2.3. Иерархия транспортных средств (`Vehicle`)

```mermaid
classDiagram
    class Vehicle {
        -string vehicleId_
        -string licensePlate_
        -double maxPayloadKg_
        -double currentLoadKg_
        -double fuelCapacityLiters_
        -double currentFuelLiters_
        -double fuelConsumptionPer100Km_
        -double odometerKm_
        -double lastServiceOdometerKm_
        -bool inMaintenance_
        +loadCargo(Cargo) void
        +calculateFuelNeeded(double) double
        +refuel(double) double
        +driveDistance(double) double
        +unloadAllCargo() void
        +isMaintenanceDue(double) bool
        +completeMaintenance() void
        +sendToMaintenance() void
    }
    class Truck {
        -int axleCount_
        -bool hasSleeperCab_
        -bool hasAdrPermit_
        -bool trailerAttached_
        +loadCargo(Cargo) void
        +calculateFuelNeeded(double) double
        +attachTrailer() void
        +detachTrailer() void
        +verifyAdrCargoEligibility(HazardousCargo) void
    }
    class DeliveryVan {
        -double cargoVolumeM3_
        -bool urbanZoneApproved_
        -bool sideSlidingDoor_
        -int maxStopsPerShift_
        +loadCargo(Cargo) void
        +calculateFuelNeeded(double) double
        +canEnterCityCenter() bool
        +estimateUrbanDeliveries(double) int
    }
    class RefrigeratedTruck {
        -double currentTempC_
        -double minSupportedTempC_
        -double maxSupportedTempC_
        -bool coolingUnitActive_
        +loadCargo(Cargo) void
        +calculateFuelNeeded(double) double
        +adjustCoolingTemperature(double) void
        +verifyPerishableSafety(PerishableCargo) void
    }

    Vehicle <|-- Truck
    Vehicle <|-- DeliveryVan
    Vehicle <|-- RefrigeratedTruck
```

### 2.4. Иерархия персонала компании (`Employee`)

```mermaid
classDiagram
    class Employee {
        -string employeeId_
        -string fullName_
        -string role_
        -double baseSalary_
        -int yearsOfExperience_
        -bool onDuty_
        +startShift() void
        +endShift() void
        +calculateMonthlySalary() double
        +calculateExperienceBonus() double
    }
    class Driver {
        -DriverLicense license_
        -double drivenHoursToday_
        -double maxDailyHours_
        -double safetyRating_
        -string assignedVehicleId_
        +calculateMonthlySalary() double
        +assignVehicle(Vehicle, int) void
        +logDrivingHours(double) void
        +restResetHours() void
        +updateSafetyRating(double) void
    }
    class Dispatcher {
        -string shiftZone_
        -int managedRoutesCount_
        -int activeAlertsCount_
        +calculateMonthlySalary() double
        +assignRouteToDriver(Driver, Route, Vehicle, int) void
        +handleTrafficAlert(TrafficMonitor, double, double) void
    }
    class Logistician {
        -string certificationCode_
        -int plannedShipmentsCount_
        -double costSavingsPercent_
        +calculateMonthlySalary() double
        +optimizeCargoConsolidation(Cargo, Vehicle) double
        +evaluateRouteCostEfficiency(Route, Vehicle, double) double
    }
    class Mechanic {
        -string specialization_
        -int certificationGrade_
        -int completedRepairsCount_
        +calculateMonthlySalary() double
        +inspectVehicle(Vehicle, double) bool
        +performRepair(Vehicle, double) double
    }

    Employee <|-- Driver
    Employee <|-- Dispatcher
    Employee <|-- Logistician
    Employee <|-- Mechanic
```

### 2.5. Иерархия 14 классов исключений (`LogisticsException`)

```mermaid
classDiagram
    class std_runtime_error
    class LogisticsException {
        -string category_
        -int errorCode_
        +formatErrorReport() string
    }
    class VehicleNotFoundException {
        -string vehicleId_
    }
    class CargoOverloadException {
        -double actualWeightKg_
        -double maxCapacityKg_
    }
    class InvalidLogisticsDataException {
        -string fieldName_
    }
    class RouteUnavailableException {
        -string routeCode_
    }
    class TemperatureViolationException {
        -double actualTempC_
        -double minTempC_
        -double maxTempC_
    }
    class WarehouseCapacityException {
        -string warehouseCode_
        -int maxCapacity_
    }
    class DriverLicenseExpiredException {
        -string driverId_
        -string licenseNumber_
    }
    class InsufficientBudgetException {
        -double requestedAmount_
        -double availableAmount_
    }
    class CustomsClearanceException {
        -string declarationNumber_
    }
    class MaintenanceRequiredException {
        -string vehicleId_
        -double odometerKm_
    }
    class OrderStatusException {
        -string orderId_
        -string currentStatus_
    }
    class HazardousMaterialViolationException {
        -int hazardClass_
    }
    class InsuranceExpiredException {
        -string policyNumber_
    }

    std_runtime_error <|-- LogisticsException
    LogisticsException <|-- VehicleNotFoundException
    LogisticsException <|-- CargoOverloadException
    LogisticsException <|-- InvalidLogisticsDataException
    LogisticsException <|-- RouteUnavailableException
    LogisticsException <|-- TemperatureViolationException
    LogisticsException <|-- WarehouseCapacityException
    LogisticsException <|-- DriverLicenseExpiredException
    LogisticsException <|-- InsufficientBudgetException
    LogisticsException <|-- CustomsClearanceException
    LogisticsException <|-- MaintenanceRequiredException
    LogisticsException <|-- OrderStatusException
    LogisticsException <|-- HazardousMaterialViolationException
    LogisticsException <|-- InsuranceExpiredException
```

---

## 3. Сводная статистика соответствия требованиям

| Показатель | Требование по заданию | Фактически в проекте | Превышение / Статус |
|---|---|---|---|
| **Всего классов** | не менее 50 | **69 классов** (55 доменных + 14 исключений) | **+38%** |
| **Количество полей (`private`)** | не менее 150 | **315 полей** (292 в доменных + 23 в исключениях) | **+110%** |
| **Содержательные поведения (без конструкторов, деструкторов и inline-геттеров)** | не менее 100 | **209 доменных бизнес-методов** (208 уникальных сигнатур без учёта `const`-перегрузки `DeliverySchedule::findOrderById`) + **1** метод исключений `formatErrorReport()` = **210** | **+109%** |
| **Ассоциации между классами** | не менее 30 | **98 чистых направленных ассоциаций** (+ 11 рёбер доменного наследования = **109 направленных связей**) | **+227%** |
| **Собственные классы исключений** | не менее 12 | **14 классов исключений** (`LogisticsException` `#2000` + 13 специализированных `#2001`–`#2013`) | **+17%** |
| **Модульное тестирование (`UnitTest++`) и покрытие** | $> 90\%$ | **10 сьютов, 47 тестов (`TEST`), 1139 проверок (`CHECK*`), 100% pass; покрытие 99.59% строк (`2410/2420`) и 100.00% функций (`605/605`)** | **Выполнено** |

> **Примечание о строгости подсчёта поведений:**
> В счётчик бизнес-методов включены **только** содержательные out-of-line методы, реализованные в `src/*.cpp`. Конструкторы, деструкторы, а также **298** inline-геттеров доменных классов и **23** inline-геттера классов исключений в счётчик поведений **не включены** и не завышают статистику.

---

## 4. Сводная таблица классов (по формату методички)

**Методология подсчёта столбцов:**
- **Поля** — число собственных `private:`-полей, объявленных непосредственно в данном классе (без дублирования унаследованных).
- **Методы** — число содержательных out-of-line методов (определённых в `src/*.cpp`), строго без конструкторов, деструкторов и inline-геттеров.
- **Ассоциации (связанные классы)** — список уникальных доменных классов, встречающихся в типах `private:`-полей и сигнатурах out-of-line бизнес-методов (параметрах и возвращаемых значениях), **без учёта наследования и самосвязей** (всего **98 чистых направленных ассоциаций**). Отношения наследования (**11 рёбер** доменного наследования) указаны отдельно пометкой *(наследует `...`)*, что в сумме даёт **109 направленных доменных связей**.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| **GeoCoordinate** | 4 | 3 | — |
| **Address** | 5 | 3 | GeoCoordinate |
| **Waypoint** | 6 | 3 | Address |
| **TrafficMonitor** | 5 | 3 | — |
| **Route** | 7 | 6 | Address, Waypoint, TrafficMonitor |
| **GPSTracker** | 5 | 4 | GeoCoordinate, Address |
| **CargoDimensions** | 4 | 3 | — |
| **Cargo** | 6 | 4 | CargoDimensions |
| **FragileCargo** | 4 | 4 | — *(наследует Cargo)* |
| **PerishableCargo** | 4 | 4 | — *(наследует Cargo)* |
| **HazardousCargo** | 4 | 4 | — *(наследует Cargo)* |
| **ExpressCargo** | 4 | 4 | — *(наследует Cargo)* |
| **CustomsDeclaration** | 7 | 3 | Cargo, Address |
| **Vehicle** | 10 | 8 | Cargo |
| **Truck** | 4 | 5 | Cargo, HazardousCargo *(наследует Vehicle)* |
| **DeliveryVan** | 4 | 4 | Cargo *(наследует Vehicle)* |
| **RefrigeratedTruck** | 4 | 4 | Cargo, PerishableCargo *(наследует Vehicle)* |
| **Trailer** | 6 | 4 | Truck |
| **Fleet** | 4 | 5 | Vehicle, Trailer, Cargo |
| **StorageRack** | 5 | 3 | Cargo |
| **StorageZone** | 6 | 4 | StorageRack, Cargo, PerishableCargo |
| **LoadingDock** | 5 | 3 | Vehicle |
| **InventoryRecord** | 6 | 3 | — |
| **Warehouse** | 7 | 6 | Address, StorageZone, LoadingDock, InventoryRecord, Cargo, Vehicle |
| **DriverLicense** | 6 | 4 | — |
| **Employee** | 6 | 4 | — |
| **Driver** | 5 | 5 | DriverLicense, Vehicle *(наследует Employee)* |
| **Dispatcher** | 3 | 3 | Driver, Route, Vehicle, TrafficMonitor *(наследует Employee)* |
| **Logistician** | 3 | 3 | Cargo, Vehicle, Route *(наследует Employee)* |
| **Mechanic** | 3 | 3 | Vehicle *(наследует Employee)* |
| **SparePart** | 5 | 3 | — |
| **MaintenanceRecord** | 7 | 3 | SparePart, Mechanic, Vehicle |
| **LoyaltyProgram** | 5 | 4 | — |
| **Customer** | 7 | 4 | Address, LoyaltyProgram |
| **ShipmentOrder** | 9 | 4 | Address, Vehicle, Cargo, Route |
| **DeliverySchedule** | 4 | 5 | ShipmentOrder |
| **TrackingEvent** | 6 | 3 | GeoCoordinate |
| **ShipmentTracker** | 4 | 4 | TrackingEvent, GPSTracker, Route |
| **Notification** | 6 | 3 | — |
| **NotificationService** | 4 | 3 | Notification, ShipmentOrder |
| **CustomerFeedback** | 6 | 3 | — |
| **DamageClaim** | 6 | 3 | Cargo |
| **CustomerSupportDesk** | 4 | 4 | CustomerFeedback, DamageClaim, Cargo |
| **InsurancePolicy** | 6 | 3 | — |
| **Invoice** | 6 | 3 | — |
| **Payment** | 5 | 3 | Invoice, Customer |
| **TaxCalculator** | 4 | 3 | — |
| **PayrollManager** | 4 | 3 | Employee |
| **FinanceAccount** | 5 | 4 | Invoice, Customer, Payment |
| **ProfitAnalyzer** | 5 | 4 | TaxCalculator |
| **FuelEfficiencyMetrics** | 5 | 4 | — |
| **FleetPerformanceReport** | 5 | 4 | — |
| **RouteCostEstimator** | 4 | 3 | Cargo, Route, Vehicle |
| **DispatchCenter** | 5 | 4 | Route, TrafficMonitor, NotificationService, ShipmentOrder, Vehicle, Driver, Cargo |
| **LogisticsCompany** | 13 | 6 | Address, Fleet, Warehouse, DeliverySchedule, FinanceAccount, TaxCalculator, PayrollManager, ProfitAnalyzer, FuelEfficiencyMetrics, FleetPerformanceReport, CustomerSupportDesk, DispatchCenter, ShipmentOrder, Customer, Cargo, Vehicle, Driver, InsurancePolicy, Invoice, Employee |
| **Исключения (14 классов)** | 23 | 1 | `std::runtime_error`, `LogisticsException` (`#2000`) + 13 специализированных классов (`#2001`–`#2013`) |
| **Итого (69 классов)** | **315** | **210** | **98 чистых доменных ассоциаций + 11 рёбер доменного наследования = 109 связей** |

---

## 5. Подробное описание каждого модуля и классов

### Модуль 1. География, маршрутизация и телеметрия (`include/GeoAndRouting.h`, `src/GeoAndRouting.cpp`)

1. **`GeoCoordinate`**
   - **Назначение:** Представляет географическую точку в системе WGS-84 (широта, долгота, высота над уровнем моря и код региона).
   - **Поля (4):** `latitude_`, `longitude_`, `elevationMeters_`, `regionCode_`.
   - **Методы (3):**
     - `distanceToKm(const GeoCoordinate& other)` — рассчитывает ортодромическое расстояние в километрах по формуле гаверсинусов ($R_{\oplus} = 6371$ км);
     - `isWithinRadiusKm(const GeoCoordinate& center, double radiusKm)` — проверяет вхождение точки в заданный радиус;
     - `calculateBearingDegrees(const GeoCoordinate& destination)` — вычисляет начальный азимут движения в градусах $[0^\circ, 360^\circ)$.

2. **`Address`**
   - **Назначение:** Структурированный почтово-географический адрес склада, клиента или пункта назначения.
   - **Поля (5):** `country_`, `city_`, `street_`, `postalCode_`, `coordinates_`.
   - **Методы (3):**
     - `isInternationalRelativeTo(const Address& other)` — определяет, является ли перевозка международной (`country_ != other.country_`);
     - `formatFullAddress()` — форматирует строку адреса вида `postalCode, country, city, street`;
     - `distanceToAddressKm(const Address& other)` — вычисляет расстояние между координатами двух адресов.
   - **Ассоциации:** `GeoCoordinate`.

3. **`Waypoint`**
   - **Назначение:** Промежуточная контрольная точка маршрута (транзитный узел, погранпереход, стоянка).
   - **Поля (6):** `waypointId_`, `name_`, `address_`, `plannedArrivalHour_`, `isMandatoryStop_`, `visited_`.
   - **Методы (3):**
     - `markVisited(double actualArrivalHour)` — фиксирует прохождение контрольной точки;
     - `calculateDelayHours(double currentHour)` — вычисляет опоздание относительно планового времени прибытия (`0.0`, если точка уже пройдена);
     - `requiresCustomsCheck(const Address& originAddress)` — проверяет необходимость таможенного досмотра при пересечении границы.
   - **Ассоциации:** `Address`.

4. **`TrafficMonitor`**
   - **Назначение:** Монитор загруженности транспортного коридора и дорожных инцидентов.
   - **Поля (5):** `corridorName_`, `congestionFactor_`, `averageSpeedKmh_`, `incidentActive_`, `lastUpdatedHour_`.
   - **Методы (3):**
     - `reportIncident(double severityMultiplier, double currentHour)` — регистрирует дорожный инцидент и умножает коэффициент загруженности;
     - `clearIncident(double currentHour)` — снимает инцидент и сбрасывает коэффициент загруженности до `1.0`;
     - `estimateTravelTimeHours(double distanceKm)` — оценивает время в пути с учётом средней скорости и коэффициента загруженности.

5. **`Route`**
   - **Назначение:** Логистический маршрут между точкой отправления и назначения с промежуточными контрольными точками и дорожными сборами.
   - **Поля (7):** `routeCode_`, `origin_`, `destination_`, `waypoints_`, `distanceKm_`, `tollCost_`, `isOpen_`.
   - **Методы (6):**
     - `addWaypoint(const Waypoint& waypoint)` — добавляет контрольную точку в маршрут;
     - `calculateTotalDistanceKm()` — рассчитывает суммарную протяжённость с учётом сегментов через все контрольные точки (`max(distanceKm_, segmentSum)`);
     - `estimateDurationHours(const TrafficMonitor& monitor)` — оценивает длительность рейса (выбрасывает `RouteUnavailableException`, если маршрут закрыт);
     - `calculateTollWithWeight(double vehicleGrossWeightKg)` — рассчитывает дорожный сбор с надбавкой для тяжёлых автопоездов ($> 12\,000$ кг: коэффициент $1.25 + 0.02 \cdot \Delta\text{т}$);
     - `closeRoute()` / `reopenRoute()` — закрывает и повторно открывает движение по маршруту.
   - **Ассоциации:** `Address`, `Waypoint`, `TrafficMonitor`.

6. **`GPSTracker`**
   - **Назначение:** Бортовой GPS-трекер транспортного средства с контролем телеметрии и заряда батареи.
   - **Поля (5):** `trackerId_`, `currentPosition_`, `speedKmh_`, `batteryPercent_`, `signalActive_`.
   - **Методы (4):**
     - `updateTelemetry(const GeoCoordinate& newPosition, double currentSpeedKmh)` — обновляет текущие координаты и скорость (требует активного сигнала);
     - `consumeBattery(double hoursActive)` — уменьшает заряд со скоростью $2.5\%/\text{ч}$ и отключает сигнал при полном разряде;
     - `distanceToDestinationKm(const Address& destination)` — вычисляет остаточное расстояние до пункта назначения;
     - `isSpeeding(double speedLimitKmh)` — фиксирует превышение установленного скоростного лимита.
   - **Ассоциации:** `GeoCoordinate`, `Address`.

---

### Модуль 2. Грузы и таможенное оформление (`include/CargoAndCustoms.h`, `src/CargoAndCustoms.cpp`)

7. **`CargoDimensions`**
   - **Назначение:** Описывает габариты ($L \times W \times H$ в сантиметрах) и физическую массу груза в килограммах.
   - **Поля (4):** `lengthCm_`, `widthCm_`, `heightCm_`, `weightKg_`.
   - **Методы (3):**
     - `calculateVolumeCubicMeters()` — вычисляет объём груза в $м^3$;
     - `calculateVolumetricWeightKg()` — вычисляет объёмный (расчётный) вес по международной формуле $(L \cdot W \cdot H) / 5000$;
     - `fitsInContainer(const CargoDimensions& containerBounds)` — проверяет вхождение груза по всем трём осям и массе в пределы контейнера.

8. **`Cargo`**
   - **Назначение:** Базовый полиморфный класс грузового отправления.
   - **Поля (6):** `cargoId_`, `description_`, `dimensions_`, `declaredValue_`, `priorityLevel_`, `isInsured_`.
   - **Методы (4):**
     - `virtual calculateHandlingFee()` — рассчитывает базовую ставку обработки (`25 + 0.4 * weightKg + 0.002 * declaredValue`);
     - `virtual requiresSpecialTransport()` — возвращает `false` для стандартного груза;
     - `assessRiskScore()` — вычисляет балльную оценку риска $[0, 100]$ по массе, ценности, приоритету и наличию страховки ($-30\%$ при страховке);
     - `markInsured()` — помечает груз как застрахованный.
   - **Ассоциации:** `CargoDimensions`.

9. **`FragileCargo` (наследник `Cargo`)**
   - **Назначение:** Хрупкий груз (оптика, электроника, стекло), чувствительный к ударным перегрузкам.
   - **Поля (4):** `maxGForce_`, `shockSensorInstalled_`, `packagingType_`, `fragilityGrade_`.
   - **Методы (4):**
     - `calculateHandlingFee() override` — добавляет к базовой обработке надбавку за класс хрупкости (`fragilityGrade * 18`) и датчик удара (`+15`);
     - `requiresSpecialTransport() override` — возвращает `true`;
     - `verifyPackagingSafety(double expectedVibrationG)` — проверяет допустимость вибрации (с датчиком удара порог повышается на $+15\%$);
     - `installShockSensor()` — устанавливает датчик контроля ударов.

10. **`PerishableCargo` (наследник `Cargo`)**
    - **Назначение:** Скоропортящийся груз (фармацевтика, продукты питания), требующий непрерывной холодовой цепи.
    - **Поля (4):** `minTempC_`, `maxTempC_`, `shelfLifeHours_`, `elapsedHours_`.
    - **Методы (4):**
      - `calculateHandlingFee() override` — добавляет сбор холодовой цепи (`65 + 0.25 * weightKg`) и надбавку за глубокую заморозку (`+25` при `minTempC_ < 0`);
      - `requiresSpecialTransport() override` — возвращает `true`;
      - `checkTemperatureCompliance(double actualTempC)` — проверяет попадание температуры в $[T_{\min}, T_{\max}]$ (выбрасывает `TemperatureViolationException`);
      - `advanceTransitTime(double hoursPassed)` — увеличивает накопленное время в пути и возвращает остаток срока годности.

11. **`HazardousCargo` (наследник `Cargo`)**
    - **Назначение:** Опасный груз классов 1–9 по международной классификации ДОПОГ (ADR) с кодом ООН (`UN`).
    - **Поля (4):** `hazardClass_`, `unCode_`, `requiresEscort_`, `adrCertificateValid_`.
    - **Методы (4):**
      - `calculateHandlingFee() override` — добавляет сбор за ADR (`120 + (10 - hazardClass) * 25`) и сопровождение (`+150`);
      - `requiresSpecialTransport() override` — возвращает `true`;
      - `validateAdrCompliance()` — проверяет валидность сертификата ADR и обязательное сопровождение для 1-го класса опасности (выбрасывает `HazardousMaterialViolationException`);
      - `calculateHazardSurcharge(double distanceKm)` — рассчитывает покилометровую надбавку за опасность и конвой.

12. **`ExpressCargo` (наследник `Cargo`)**
    - **Назначение:** Срочный экспресс-груз с жёстким дедлайном доставки и штрафными санкциями за просрочку.
    - **Поля (4):** `maxDeliveryHours_`, `expressTier_`, `guaranteedSlot_`, `penaltyPerLateHour_`.
    - **Методы (4):**
      - `calculateHandlingFee() override` — применяет экспресс-коэффициент `1.45` к базовой обработке + сбор за гарантированный слот (`+40` или `+15`);
      - `requiresSpecialTransport() override` — возвращает `true`;
      - `calculateLatePenalty(double actualDeliveryHours)` — вычисляет сумму штрафа при превышении `maxDeliveryHours_`;
      - `canMeetDeadline(double estimatedTransitHours)` — проверяет выполнимость срока доставки.

13. **`CustomsDeclaration`**
    - **Назначение:** Таможенная декларация для экспортно-импортного оформления груза при пересечении границ.
    - **Поля (7):** `declarationNumber_`, `cargoId_`, `originCountry_`, `destinationCountry_`, `hsCode_`, `dutyRatePercent_`, `isCleared_`.
    - **Методы (3):**
      - `calculateCustomsDuty(const Cargo& cargo)` — вычисляет сумму таможенной пошлины от объявленной стоимости груза;
      - `verifyCrossBorderCompliance(const Address&, const Address&, const Cargo&)` — проверяет длину кода ТН ВЭД ($\ge 4$ символов), международный характер маршрута, совпадение ID груза и стран (выбрасывает `CustomsClearanceException`), а для `HazardousCargo` дополнительно валидирует ADR;
      - `clearCustoms(const Address&, const Address&, const Cargo&)` — проводит таможенную очистку, устанавливает `isCleared_ = true` и возвращает размер пошлины.
    - **Ассоциации:** `Cargo`, `Address`.

---

### Модуль 3. Автопарк и транспортные средства (`include/FleetAndVehicles.h`, `src/FleetAndVehicles.cpp`)

14. **`Vehicle`**
    - **Назначение:** Базовый полиморфный класс транспортного средства с контролем загрузки, топлива, пробега и регламентного ТО.
    - **Поля (10):** `vehicleId_`, `licensePlate_`, `maxPayloadKg_`, `currentLoadKg_`, `fuelCapacityLiters_`, `currentFuelLiters_`, `fuelConsumptionPer100Km_`, `odometerKm_`, `lastServiceOdometerKm_`, `inMaintenance_`.
    - **Методы (8):**
      - `virtual loadCargo(const Cargo& cargo)` — загружает груз с проверкой статуса ТО (`MaintenanceRequiredException`) и перегруза (`CargoOverloadException`);
      - `virtual calculateFuelNeeded(double distanceKm)` — вычисляет расход топлива на заданную дистанцию;
      - `refuel(double liters)` — дозаправляет бак с ограничением по объёму и возвращает фактически залитые литры;
      - `driveDistance(double distanceKm)` — выполняет пробег, проверяет ТО (интервал `15 000` км) и остаток топлива, обновляет одометр и бак;
      - `unloadAllCargo()` — полностью разгружает кузов;
      - `isMaintenanceDue(double serviceIntervalKm)` — проверяет, достигнут ли межсервисный пробег;
      - `completeMaintenance()` / `sendToMaintenance()` — переводит ТС в ремонт или возвращает в строй с обновлением `lastServiceOdometerKm_`.
    - **Ассоциации:** `Cargo`.

15. **`Truck` (наследник `Vehicle`)**
    - **Назначение:** Магистральный тягач с поддержкой сцепки полуприцепа и допуска ДОПОГ (ADR).
    - **Поля (4):** `axleCount_`, `hasSleeperCab_`, `hasAdrPermit_`, `trailerAttached_`.
    - **Методы (5):**
      - `loadCargo(const Cargo& cargo) override` — при загрузке `HazardousCargo` проверяет допуск ADR, затем вызывает `Vehicle::loadCargo`;
      - `calculateFuelNeeded(double distanceKm) override` — увеличивает расход топлива на $+15\%$ при сцепленном полуприцепе;
      - `attachTrailer()` / `detachTrailer()` — фиксирует сцепку/расцепку полуприцепа;
      - `verifyAdrCargoEligibility(const HazardousCargo& hazmat)` — проверяет сертификацию груза и наличие ADR-разрешения у тягача (`HazardousMaterialViolationException`).
    - **Ассоциации:** `Cargo`, `HazardousCargo`.

16. **`DeliveryVan` (наследник `Vehicle`)**
    - **Назначение:** Городской развозной фургон «последней мили» с контролем объёма кузова и допуска в центр города.
    - **Поля (4):** `cargoVolumeM3_`, `urbanZoneApproved_`, `sideSlidingDoor_`, `maxStopsPerShift_`.
    - **Методы (4):**
      - `loadCargo(const Cargo& cargo) override` — запрещает опасные грузы (`HazardousMaterialViolationException`) и проверяет объём кузова в $м^3$ (`CargoOverloadException`);
      - `calculateFuelNeeded(double distanceKm) override` — учитывает городской цикл ($+8\%$ при `urbanZoneApproved_`);
      - `canEnterCityCenter()` — проверяет разрешение въезда в центр и техническую исправность;
      - `estimateUrbanDeliveries(double shiftHours)` — оценивает число доставок за смену ($3.5$ остановки/ч с боковой дверью или $2.5$ без неё, не выше `maxStopsPerShift_`).
    - **Ассоциации:** `Cargo`.

17. **`RefrigeratedTruck` (наследник `Vehicle`)**
    - **Назначение:** Изотермический авторефрижератор с управляемой холодильной установкой.
    - **Поля (4):** `currentTempC_`, `minSupportedTempC_`, `maxSupportedTempC_`, `coolingUnitActive_`.
    - **Методы (4):**
      - `loadCargo(const Cargo& cargo) override` — запрещает опасные грузы и валидирует температурный режим для `PerishableCargo`;
      - `calculateFuelNeeded(double distanceKm) override` — добавляет $+12\%$ к расходу топлива при активной холодильной установке;
      - `adjustCoolingTemperature(double targetTempC)` — задаёт целевую температуру в допустимом диапазоне (иначе `TemperatureViolationException`) и активирует установку;
      - `verifyPerishableSafety(const PerishableCargo& cargo)` — проверяет активность установки и соответствие температуры требованиям груза.
    - **Ассоциации:** `Cargo`, `PerishableCargo`.

18. **`Trailer`**
    - **Назначение:** Магистральный полуприцеп (тентованный, рефрижераторный и др.) для сцепки с тягачом.
    - **Поля (6):** `trailerId_`, `trailerType_`, `maxWeightKg_`, `currentWeightKg_`, `lengthMeters_`, `isCoupled_`.
    - **Методы (4):**
      - `coupleToTruck(Truck& truck)` / `decoupleFromTruck(Truck& truck)` — синхронно сцепляет/расцепляет полуприцеп с тягачом;
      - `loadTrailerWeight(double weightKg)` — добавляет массу груза с защитой от перегруза (`CargoOverloadException`);
      - `remainingCapacityKg()` — возвращает остаточную грузоподъёмность.
    - **Ассоциации:** `Truck`.

19. **`Fleet`**
    - **Назначение:** Реестр автопарка транспортной компании (агрегация полиморфных `Vehicle*` и композиция `Trailer`).
    - **Поля (4):** `fleetName_`, `vehicles_`, `trailers_`, `activeHubCity_`.
    - **Методы (5):**
      - `registerVehicle(Vehicle* vehicle)` — регистрирует транспортное средство в парке;
      - `addTrailer(const Trailer& trailer)` — добавляет полуприцеп;
      - `findVehicleById(const std::string& vehicleId)` — ищет ТС по идентификатору (`VehicleNotFoundException`);
      - `findAvailableVehicleForCargo(const Cargo& cargo)` — подбирает исправное ТС с учётом массы, объёма, ADR-допуска и температурного диапазона рефрижератора (`VehicleNotFoundException`);
      - `calculateTotalFleetCapacityKg()` — суммирует грузоподъёмность всех ТС и полуприцепов.
    - **Ассоциации:** `Vehicle`, `Trailer`, `Cargo`.

---

### Модуль 4. Складская логистика (`include/Warehousing.h`, `src/Warehousing.cpp`)

20. **`StorageRack`**
    - **Назначение:** Многоярусный складской стеллаж с контролем числа полок и предельной нагрузки.
    - **Поля (5):** `rackCode_`, `maxWeightKg_`, `currentWeightKg_`, `shelfLevels_`, `occupiedShelves_`.
    - **Методы (3):**
      - `placeCargo(const Cargo& cargo)` — размещает груз на свободной полке (проверяет `WarehouseCapacityException` и `CargoOverloadException`);
      - `removeCargoWeight(double weightKg)` — снимает груз и освобождает полку;
      - `utilizationPercent()` — вычисляет загрузку стеллажа в процентах.
    - **Ассоциации:** `Cargo`.

21. **`StorageZone`**
    - **Назначение:** Специализированная складская зона (обычная, холодильная, ADR) с набором стеллажей.
    - **Поля (6):** `zoneCode_`, `zoneType_`, `targetTempC_`, `maxRacks_`, `racks_`, `hazmatCertified_`.
    - **Методы (4):**
      - `addRack(const StorageRack& rack)` — устанавливает стеллаж в пределах квоты `maxRacks_` (`WarehouseCapacityException`);
      - `storeCargoInZone(const Cargo& cargo)` — проверяет ADR-сертификацию и климат, подбирает подходящий стеллаж;
      - `validateZoneClimate(const PerishableCargo& cargo)` — сверяет температуру зоны с диапазоном груза;
      - `calculateZoneLoadKg()` — подсчитывает суммарную массу всех грузов в зоне.
    - **Ассоциации:** `StorageRack`, `Cargo`, `PerishableCargo`.

22. **`LoadingDock`**
    - **Назначение:** Погрузочно-разгрузочная рампа терминала.
    - **Поля (5):** `dockNumber_`, `maxVehicleLengthM_`, `isOccupied_`, `currentVehicleId_`, `throughputTonsPerHour_`.
    - **Методы (3):**
      - `assignVehicle(const Vehicle& vehicle)` — закрепляет исправное ТС за свободной рампой (`WarehouseCapacityException`, `MaintenanceRequiredException`);
      - `releaseDock()` — освобождает рампу после завершения работ;
      - `estimateLoadingHours(double cargoWeightKg)` — рассчитывает нормативное время погрузки в часах.
    - **Ассоциации:** `Vehicle`.

23. **`InventoryRecord`**
    - **Назначение:** Инвентарная карточка хранения груза на складе.
    - **Поля (6):** `recordId_`, `cargoId_`, `warehouseCode_`, `zoneCode_`, `storedHours_`, `inspected_`.
    - **Методы (3):**
      - `incrementStorageTime(double additionalHours)` — наращивает длительность ответственного хранения;
      - `markInspected()` — проставляет отметку прохождения складского аудита;
      - `calculateStorageFee(double hourlyRate)` — рассчитывает стоимость хранения по часовой ставке.

24. **`Warehouse`**
    - **Назначение:** Распределительный складской терминал, объединяющий зоны, рампы и реестр инвентарных записей.
    - **Поля (7):** `warehouseCode_`, `name_`, `address_`, `zones_`, `docks_`, `records_`, `maxTotalCapacityKg_`.
    - **Методы (6):**
      - `addStorageZone(const StorageZone& zone)` — добавляет зону (запрещает дубликаты кода);
      - `addLoadingDock(const LoadingDock& dock)` — регистрирует погрузочную рампу;
      - `receiveCargo(const Cargo& cargo, const std::string& zoneCode)` — проверяет общую вместимость склада (`WarehouseCapacityException`), размещает груз в зоне и создаёт `InventoryRecord`;
      - `dispatchCargo(const std::string& cargoId, const Cargo& cargo, Vehicle& vehicle)` — списывает груз со склада и загружает в транспорт;
      - `calculateCurrentInventoryKg()` — возвращает суммарную массу остатков по всем зонам;
      - `auditAllRecords()` — проводит инвентаризацию всех непроверенных записей и возвращает их количество.
    - **Ассоциации:** `Address`, `StorageZone`, `LoadingDock`, `InventoryRecord`, `Cargo`, `Vehicle`.

---

### Модуль 5. Персонал и техническое обслуживание (`include/StaffAndMaintenance.h`, `src/StaffAndMaintenance.cpp`)

25. **`DriverLicense`**
    - **Назначение:** Водительское удостоверение с категорией, сроком действия, допуском ADR и учётом штрафных баллов.
    - **Поля (6):** `licenseNumber_`, `category_`, `issueYear_`, `expiryYear_`, `adrEndorsed_`, `penaltyPoints_`.
    - **Методы (4):**
      - `isValidInYear(int currentYear)` — проверяет срок действия и отсутствие лишения прав (`penaltyPoints_ < 12`);
      - `validateForYear(const std::string& driverId, int currentYear)` — выбрасывает `DriverLicenseExpiredException` при недействительных правах;
      - `canOperateHeavyTruck()` — проверяет наличие тяжёлых категорий (`C`, `CE`, `C1E`);
      - `addPenaltyPoints(int points)` — начисляет штрафные баллы.

26. **`Employee`**
    - **Назначение:** Базовый полиморфный класс сотрудника логистической компании.
    - **Поля (6):** `employeeId_`, `fullName_`, `role_`, `baseSalary_`, `yearsOfExperience_`, `onDuty_`.
    - **Методы (4):**
      - `startShift()` / `endShift()` — открывает и закрывает рабочую смену;
      - `virtual calculateMonthlySalary()` — возвращает оклад + стажевую надбавку;
      - `calculateExperienceBonus()` — начисляет $+2\%$ за год стажа (максимум $+30\%$).

27. **`Driver` (наследник `Employee`)**
    - **Назначение:** Штатный водитель с тахографом рабочего времени и рейтингом безопасности вождения.
    - **Поля (5):** `license_`, `drivenHoursToday_`, `maxDailyHours_`, `safetyRating_`, `assignedVehicleId_`.
    - **Методы (5):**
      - `calculateMonthlySalary() override` — добавляет премию за безопасное вождение (`+150` при рейтинге $\ge 4.5$) и допуск ADR (`+200`);
      - `assignVehicle(const Vehicle& vehicle, int currentYear)` — проверяет действительность прав, исправность ТС и категорию `C`/`CE`/`C1E` для `Truck` и `RefrigeratedTruck`;
      - `logDrivingHours(double hours)` — учитывает часы вождения с контролем суточного лимита;
      - `restResetHours()` — обнуляет счётчик тахографа после отдыха;
      - `updateSafetyRating(double tripScore)` — обновляет рейтинг по экспоненциальному сглаживанию (`0.8 * old + 0.2 * tripScore`).
    - **Ассоциации:** `DriverLicense`, `Vehicle`.

28. **`Dispatcher` (наследник `Employee`)**
    - **Назначение:** Диспетчер сменной зоны, координирующий водителей и инциденты на трассах.
    - **Поля (3):** `shiftZone_`, `managedRoutesCount_`, `activeAlertsCount_`.
    - **Методы (3):**
      - `calculateMonthlySalary() override` — начисляет бонус за сопровождённые маршруты (`+25` за маршрут) и обработанные инциденты (`+10`);
      - `assignRouteToDriver(Driver&, const Route&, const Vehicle&, int)` — проверяет открытость маршрута (`RouteUnavailableException`), назначает водителю ТС и инкрементирует счётчик;
      - `handleTrafficAlert(TrafficMonitor&, double, double)` — передаёт инцидент в монитор трафика.
    - **Ассоциации:** `Driver`, `Route`, `Vehicle`, `TrafficMonitor`.

29. **`Logistician` (наследник `Employee`)**
    - **Назначение:** Инженер-логист по консолидации грузов и анализу себестоимости маршрутов.
    - **Поля (3):** `certificationCode_`, `plannedShipmentsCount_`, `costSavingsPercent_`.
    - **Методы (3):**
      - `calculateMonthlySalary() override` — добавляет премию за достигнутую экономию (`baseSalary * costSavingsPercent / 100`) и спланированные отправки (`+15`);
      - `optimizeCargoConsolidation(const Cargo&, const Vehicle&)` — рассчитывает коэффициент загрузки ТС, обновляет средний процент экономии (до $20\%$) и проверяет перегруз (`CargoOverloadException`);
      - `evaluateRouteCostEfficiency(const Route&, const Vehicle&, double)` — вычисляет прямую стоимость 1 км пробега (топливо + дорожные сборы).
    - **Ассоциации:** `Cargo`, `Vehicle`, `Route`.

30. **`Mechanic` (наследник `Employee`)**
    - **Назначение:** Сервисный механик автопарка.
    - **Поля (3):** `specialization_`, `certificationGrade_`, `completedRepairsCount_`.
    - **Методы (3):**
      - `calculateMonthlySalary() override` — добавляет доплату за разряд (`grade * 75`) и выполненные ремонты (`count * 30`);
      - `inspectVehicle(const Vehicle&, double serviceIntervalKm)` — проверяет допуск ТС к выходу на линию;
      - `performRepair(Vehicle&, double laborHours)` — завершает ремонт ТС и рассчитывает стоимость нормо-часов `(40 + grade * 10) * laborHours`.
    - **Ассоциации:** `Vehicle`.

31. **`SparePart`**
    - **Назначение:** Позиция склада автозапчастей и расходных материалов.
    - **Поля (5):** `partNumber_`, `partName_`, `unitCost_`, `stockQuantity_`, `compatibleCategory_`.
    - **Методы (3):**
      - `consumeStock(int quantity)` — списывает запчасти со склада и возвращает их стоимость;
      - `restock(int quantity)` — пополняет складской остаток;
      - `calculateTotalStockValue()` — вычисляет общую стоимость остатка.

32. **`MaintenanceRecord`**
    - **Назначение:** Заказ-наряд (акт) на проведение технического обслуживания или ремонта ТС.
    - **Поля (7):** `recordId_`, `vehicleId_`, `serviceType_`, `odometerAtServiceKm_`, `laborCost_`, `partsCost_`, `completed_`.
    - **Методы (3):**
      - `addSparePartUsage(SparePart& part, int quantity)` — списывает использованные запчасти в акт ТО;
      - `executeService(Mechanic& mechanic, Vehicle& vehicle, double laborHours)` — сверяет ID ТС, проводит ремонт силами механика и закрывает акт;
      - `totalServiceCost()` — возвращает полную сумму работ и запчастей.
    - **Ассоциации:** `SparePart`, `Mechanic`, `Vehicle`.

---

### Модуль 6. Клиенты, заказы и трекинг отправлений (`include/CustomersAndOrders.h`, `src/CustomersAndOrders.cpp`)

33. **`LoyaltyProgram`**
    - **Назначение:** Накопительная корпоративная программа лояльности (уровни `Bronze` 0%, `Silver` 5% от 500 баллов, `Gold` 10% от 2000 баллов, `Platinum` 15% от 5000 баллов).
    - **Поля (5):** `programCode_`, `tierName_`, `points_`, `discountPercent_`, `totalOrdersCount_`.
    - **Методы (4):**
      - `awardPoints(double orderAmount)` — начисляет 1 балл за каждые 10 у.е. суммы заказа и пересчитывает статус;
      - `recalculateTier()` — актуализирует уровень и процент скидки;
      - `calculateDiscountedPrice(double basePrice)` — применяет текущую скидку к тарифу;
      - `redeemPoints(int pointsToRedeem)` — списывает баллы по курсу `0.5` у.е. за балл и обновляет уровень.

34. **`Customer`**
    - **Назначение:** Профиль корпоративного клиента с кредитным лимитом, балансом задолженности и программой лояльности.
    - **Поля (7):** `customerId_`, `companyName_`, `contactEmail_`, `address_`, `creditLimit_`, `balanceDue_`, `loyalty_`.
    - **Методы (4):**
      - `canAffordOrder(double orderCost)` — проверяет укладывание заказа в свободный кредитный лимит;
      - `chargeAccount(double amount)` — увеличивает дебиторскую задолженность (`InsufficientBudgetException` при превышении лимита);
      - `recordPayment(double amount)` — погашает задолженность;
      - `applyLoyaltyForOrder(double baseCost)` — применяет скидку лояльности и начисляет бонусные баллы.
    - **Ассоциации:** `Address`, `LoyaltyProgram`.

35. **`ShipmentOrder`**
    - **Назначение:** Заказ на грузоперевозку с конечным автоматом допустимых статусов (`CREATED` $\to$ `ASSIGNED` $\to$ `IN_TRANSIT` $\to$ `DELIVERED`, отмена `CANCELLED` допустима только из `CREATED`/`ASSIGNED`).
    - **Поля (9):** `orderId_`, `customerId_`, `cargoId_`, `origin_`, `destination_`, `status_`, `quotedPrice_`, `assignedVehicleId_`, `assignedDriverId_`.
    - **Методы (4):**
      - `assignResources(const Vehicle& vehicle, const std::string& driverId)` — закрепляет ТС и водителя за заказом в статусе `CREATED` и переводит его в `ASSIGNED`;
      - `transitionStatus(const std::string& nextStatus)` — выполняет валидируемый переход статуса (`OrderStatusException` при нарушении);
      - `cancelOrder()` — переводит заказ в статус `CANCELLED`;
      - `calculateEstimatedCost(const Cargo&, const Route&, double ratePerKm)` — рассчитывает стоимость с учётом расстояния, обработки, дорожных сборов и ADR-надбавки.
    - **Ассоциации:** `Address`, `Vehicle`, `Cargo`, `Route`.

36. **`DeliverySchedule`**
    - **Назначение:** Суточное расписание заказов с лимитом пропускной способности.
    - **Поля (4):** `scheduleId_`, `activeOrders_`, `maxDailyOrders_`, `operatingDate_`.
    - **Методы (5):**
      - `scheduleOrder(const ShipmentOrder& order)` — добавляет заказ в расписание (`OrderStatusException` при переполнении);
      - `findOrderById(const std::string& orderId)` (`non-const` и `const` перегрузки) — находит заказ по ID (`OrderStatusException` при отсутствии);
      - `updateOrderStatus(const std::string& orderId, const std::string& nextStatus)` — изменяет статус найденного заказа;
      - `countOrdersByStatus(const std::string& status)` — подсчитывает число заказов в указанном статусе.
    - **Ассоциации:** `ShipmentOrder`.

37. **`TrackingEvent`**
    - **Назначение:** Запись журнала прохождения отправления (координаты, метка времени, примечание).
    - **Поля (6):** `eventId_`, `orderId_`, `locationName_`, `timestampHour_`, `statusNote_`, `position_`.
    - **Методы (3):**
      - `formatEventLog()` — форматирует строку лога `[eventId | Order orderId | t=X.XXh] location: note`;
      - `isDelayEvent()` — регистронезависимо определяет наличие признака задержки (`"delay"`);
      - `distanceFromOriginKm(const GeoCoordinate& originCoords)` — вычисляет удаление события от точки отправления.
    - **Ассоциации:** `GeoCoordinate`.

38. **`ShipmentTracker`**
    - **Назначение:** Подсистема отслеживания прогресса доставки и хронологии событий по заказам.
    - **Поля (4):** `trackerSystemId_`, `events_`, `activeOrderId_`, `lastKnownProgressPercent_`.
    - **Методы (4):**
      - `recordEvent(const TrackingEvent& event)` — записывает событие трекинга;
      - `updateProgressFromGPS(const GPSTracker& gps, const Route& route)` — вычисляет процент выполнения маршрута $[0\%, 100\%]$ по текущим GPS-координатам;
      - `getOrderTimeline(const std::string& orderId)` — возвращает отсортированную по времени (`std::stable_sort`) хронологию заказа;
      - `hasDeliveryCompleted(const std::string& orderId)` — проверяет наличие события подтверждённой доставки (`"delivered"`).
    - **Ассоциации:** `TrackingEvent`, `GPSTracker`, `Route`.

---

### Модуль 7. Клиентский сервис и коммуникации (`include/CustomerServiceAndComms.h`, `src/CustomerServiceAndComms.cpp`)

39. **`Notification`**
    - **Назначение:** Адресное уведомление получателю с каналом доставки (SMS/Email) и приоритетом `1..5`.
    - **Поля (6):** `notificationId_`, `recipientId_`, `channel_`, `message_`, `priority_`, `sent_`.
    - **Методы (3):**
      - `dispatchNotification()` — отмечает уведомление отправленным (защита от повторной отправки);
      - `escalatePriority()` — повышает приоритет на 1 до потолка `5`;
      - `formatSummary()` — формирует сводную строку статуса `[PENDING]`/`[SENT]`.

40. **`NotificationService`**
    - **Назначение:** Сервис очередей клиентских оповещений по заказам.
    - **Поля (4):** `serviceName_`, `queue_`, `sentCount_`, `smsEnabled_`.
    - **Методы (3):**
      - `enqueueOrderAlert(const ShipmentOrder& order, const std::string& text, int priority)` — ставит уведомление в очередь (канал `SMS` или `Email`);
      - `processQueue()` — рассылает все ожидающие уведомления и возвращает число отправленных;
      - `countPendingNotifications()` — подсчитывает неразосланные сообщения.
    - **Ассоциации:** `Notification`, `ShipmentOrder`.

41. **`CustomerFeedback`**
    - **Назначение:** Клиентский отзыв с оценкой `1..5` и статусом отработки.
    - **Поля (6):** `feedbackId_`, `customerId_`, `orderId_`, `rating_`, `comment_`, `resolved_`.
    - **Методы (3):**
      - `isPositive()` — возвращает `true` при оценке $\ge 4$;
      - `markResolved()` — закрывает обращение;
      - `calculateSatisfactionImpact()` — рассчитывает вклад в индекс удовлетворённости `(rating - 3) * 20` (от `-40` до `+40`).

42. **`DamageClaim`**
    - **Назначение:** Претензия клиента на возмещение ущерба грузу с жизненным циклом `OPEN` $\to$ `UNDER_REVIEW` $\to$ `APPROVED`/`REJECTED`.
    - **Поля (6):** `claimId_`, `orderId_`, `cargoId_`, `claimedAmount_`, `approvedAmount_`, `status_`.
    - **Методы (3):**
      - `evaluateClaim(const Cargo& cargo, double damageRatio)` — оценивает обоснованный ущерб `min(claimedAmount, declaredValue * damageRatio)` и переводит статус в `UNDER_REVIEW`;
      - `approveClaim(double approvedSum)` — утверждает компенсацию (`APPROVED`);
      - `rejectClaim()` — отклоняет претензию (`REJECTED`).
    - **Ассоциации:** `Cargo`.

43. **`CustomerSupportDesk`**
    - **Назначение:** Круглосуточный центр обработки клиентских отзывов и претензий.
    - **Поля (4):** `deskName_`, `feedbacks_`, `claims_`, `openTicketsCount_`.
    - **Методы (4):**
      - `submitFeedback(const CustomerFeedback& feedback)` — регистрирует отзыв и обновляет счётчик открытых тикетов;
      - `fileDamageClaim(DamageClaim claim, const Cargo& cargo, double damageRatio)` — оценивает и регистрирует претензию;
      - `calculateAverageRating()` — вычисляет средний рейтинг по всем отзывам;
      - `resolveAllFeedbacks()` — массово закрывает открытые отзывы.
    - **Ассоциации:** `CustomerFeedback`, `DamageClaim`, `Cargo`.

---

### Модуль 8. Финансы, страхование и расчёт ФОТ (`include/FinanceAndInsurance.h`, `src/FinanceAndInsurance.cpp`)

44. **`InsurancePolicy`**
    - **Назначение:** Договор страхования груза или транспортного средства с лимитом покрытия и сроком действия.
    - **Поля (6):** `policyNumber_`, `insuredEntityId_`, `coverageLimit_`, `premiumAmount_`, `expiryYear_`, `active_`.
    - **Методы (3):**
      - `validateActiveInYear(int currentYear)` — проверяет активность и срок действия полиса (`InsuranceExpiredException`);
      - `calculateClaimPayout(double damageAmount, int currentYear)` — вычисляет страховое возмещение в пределах `coverageLimit_`;
      - `renewPolicy(int newExpiryYear, double newPremium)` — продлевает и реактивирует полис.

45. **`Invoice`**
    - **Назначение:** Платёжный счёт-фактура клиенту за выполненный заказ (базовая сумма + НДС).
    - **Поля (6):** `invoiceNumber_`, `orderId_`, `customerId_`, `subtotal_`, `taxAmount_`, `paid_`.
    - **Методы (3):**
      - `calculateTotalDue()` — возвращает `subtotal_ + taxAmount_`;
      - `markPaid()` — переводит счёт в оплаченный статус (с защитой от двойной оплаты);
      - `applyLateFee(double feePercent)` — начисляет пеню за просрочку на неоплаченный счёт.

46. **`Payment`**
    - **Назначение:** Платёжная транзакция по оплате выставленного счёта.
    - **Поля (5):** `paymentId_`, `invoiceNumber_`, `amount_`, `method_`, `confirmed_`.
    - **Методы (3):**
      - `processPayment(Invoice& invoice, Customer& customer)` — проверяет соответствие счёта и полноту суммы (`InsufficientBudgetException`), погашает долг клиента и подтверждает платёж;
      - `isHighValuePayment()` — определяет крупный платёж ($\ge 10\,000$ у.е.);
      - `generateReceipt()` — формирует текстовую квитанцию (`PENDING`/`CONFIRMED`).
    - **Ассоциации:** `Invoice`, `Customer`.

47. **`TaxCalculator`**
    - **Назначение:** Налоговый модуль расчёта НДС, налога на прибыль и совокупной налоговой нагрузки.
    - **Поля (4):** `jurisdiction_`, `vatRatePercent_`, `corporateTaxRatePercent_`, `customsDutyFactor_`.
    - **Методы (3):**
      - `calculateVat(double netAmount)` — вычисляет сумму НДС;
      - `calculateCorporateTax(double grossProfit)` — вычисляет налог на положительную валовую прибыль (`0.0` при убытке);
      - `calculateTotalTaxBurden(double revenue, double taxableProfit)` — суммирует НДС и налог на прибыль.

48. **`PayrollManager`**
    - **Назначение:** Подсистема полиморфного расчёта и выплаты заработной платы персоналу.
    - **Поля (4):** `departmentCode_`, `totalPaidYtd_`, `bonusPoolPercent_`, `taxWithholdingRate_`.
    - **Методы (3):**
      - `calculateNetSalary(const Employee& employee)` — вычисляет зарплату «на руки» с учётом премиального фонда и подоходного удержания;
      - `processPayroll(const std::vector<Employee*>& staff, double& companyBalance)` — рассчитывает месячный ФОТ полиморфно по `employee->calculateMonthlySalary()`, проверяет достаточность средств (`InsufficientBudgetException`) и обновляет `totalPaidYtd_`;
      - `estimateAnnualPayroll(const std::vector<Employee*>& staff)` — прогнозирует годовой ФОТ.
    - **Ассоциации:** `Employee`.

49. **`FinanceAccount`**
    - **Назначение:** Расчётный счёт логистической компании с контролем неснижаемого резервного остатка.
    - **Поля (5):** `accountNumber_`, `companyBalance_`, `totalRevenue_`, `totalExpenses_`, `reserveMinimum_`.
    - **Методы (4):**
      - `depositRevenue(double amount)` — зачисляет выручку;
      - `withdrawExpense(double amount)` — списывает расходы при условии сохранения `reserveMinimum_` (`InsufficientBudgetException`);
      - `collectInvoicePayment(Invoice&, Customer&, Payment&)` — проводит оплату счёта и зачисляет поступление на баланс;
      - `calculateReserveRatio()` — вычисляет коэффициент покрытия резерва (`companyBalance_ / reserveMinimum_`).
    - **Ассоциации:** `Invoice`, `Customer`, `Payment`.

50. **`ProfitAnalyzer`**
    - **Назначение:** Анализатор финансовых результатов (выручка, расходы на топливо/ТО/ФОТ, чистая прибыль и маржинальность).
    - **Поля (5):** `periodLabel_`, `revenueTotal_`, `fuelExpenseTotal_`, `maintenanceExpenseTotal_`, `payrollExpenseTotal_`.
    - **Методы (4):**
      - `recordFinancials(double revenue, double fuel, double maintenance, double payroll)` — накапливает статьи доходов и расходов;
      - `calculateNetProfit(const TaxCalculator& taxCalculator)` — рассчитывает чистую прибыль после корпоративного налога;
      - `calculateProfitMarginPercent()` — вычисляет рентабельность по валовой прибыли;
      - `generateFinancialSummary(const TaxCalculator& taxCalculator)` — формирует структурированный финансовый отчёт.
    - **Ассоциации:** `TaxCalculator`.

---

### Модуль 9. Аналитика, диспетчеризация и фасад компании (`include/AnalyticsAndCompany.h`, `src/AnalyticsAndCompany.cpp`)

51. **`FuelEfficiencyMetrics`**
    - **Назначение:** Учёт расхода топлива, затрат на ГСМ и углеродного следа ($\text{CO}_2$) автопарка.
    - **Поля (5):** `reportId_`, `totalDistanceKm_`, `totalFuelLiters_`, `fuelPricePerLiter_`, `co2KgPerLiter_`.
    - **Методы (4):**
      - `recordTrip(double distanceKm, double fuelUsedLiters)` — добавляет данные завершённого рейса;
      - `calculateAverageLitersPer100Km()` — вычисляет средний расход л/100 км;
      - `calculateFuelCostTotal()` — рассчитывает суммарные затраты на топливо;
      - `calculateCarbonFootprintKg()` — рассчитывает выбросы $\text{CO}_2$ в килограммах.

52. **`FleetPerformanceReport`**
    - **Назначение:** Отчёт эксплуатационной эффективности и соблюдения SLA доставки в срок (OTD).
    - **Поля (5):** `reportPeriod_`, `completedOrders_`, `onTimeOrders_`, `totalRevenue_`, `averageLoadFactorPercent_`.
    - **Методы (4):**
      - `recordOrderOutcome(bool onTime, double orderRevenue, double loadFactorPercent)` — регистрирует итоги доставки и пересчитывает среднюю загрузку;
      - `calculateOnTimeRatePercent()` — вычисляет долю доставок в срок (OTD%);
      - `calculateRevenuePerOrder()` — вычисляет среднюю выручку на заказ;
      - `isMeetingSla(double targetOnTimePercent)` — проверяет выполнение целевого SLA (по умолчанию $\ge 90\%$).

53. **`RouteCostEstimator`**
    - **Назначение:** Калькулятор полной себестоимости перевозки и сравнительного выбора оптимального маршрута.
    - **Поля (4):** `baseRatePerKm_`, `weightSurchargePerKg_`, `expressMultiplier_`, `hazmatFlatFee_`.
    - **Методы (3):**
      - `estimateShipmentCost(const Cargo&, const Route&, const Vehicle&, double fuelPricePerLiter)` — калькулирует тариф по дистанции, массе, топливу, дорожным сборам, обработке, а также применяет экспресс-коэффициент (`ExpressCargo`) и фиксированный сбор ADR (`HazardousCargo`);
      - `compareRoutes(const Route&, const Route&, const Cargo&, const Vehicle&, double)` — сравнивает два маршрута и возвращает более выгодный с суммой экономии;
      - `calculateBreakEvenPrice(double totalDirectCost, double targetMarginPercent)` — вычисляет цену безубыточности для целевой маржи.
    - **Ассоциации:** `Cargo`, `Route`, `Vehicle`.

54. **`DispatchCenter`**
    - **Назначение:** Центральный диспетчерский узел, управляющий маршрутами, мониторингом пробок, уведомлениями и выпуском заказов на линию.
    - **Поля (5):** `centerName_`, `activeRoutes_`, `trafficMonitor_`, `notificationService_`, `activeDispatchesCount_`.
    - **Методы (4):**
      - `registerRoute(const Route& route)` — регистрирует маршрут в диспетчерской сети;
      - `findRouteByCode(const std::string& routeCode)` — находит маршрут (`RouteUnavailableException`);
      - `dispatchOrder(ShipmentOrder&, Vehicle&, Driver&, const Cargo&, const std::string& routeCode, int currentYear)` — проверяет маршрут и ТО, назначает водителя, загружает груз, переводит заказ в `IN_TRANSIT`, ставит уведомление в очередь и возвращает ETA в часах;
      - `reportCorridorDelay(double severityMultiplier, double currentHour)` — фиксирует задержку в транспортном коридоре.
    - **Ассоциации:** `Route`, `TrafficMonitor`, `NotificationService`, `ShipmentOrder`, `Vehicle`, `Driver`, `Cargo`.

55. **`LogisticsCompany` (Главный фасад системы)**
    - **Назначение:** Центральный фасадный класс транспортно-логистической компании, оркестрирующий все 9 функциональных подсистем.
    - **Поля (13):** `companyName_`, `headquarters_`, `fleet_`, `warehouses_`, `schedule_`, `finance_`, `taxCalculator_`, `payrollManager_`, `profitAnalyzer_`, `fuelMetrics_`, `performanceReport_`, `supportDesk_`, `dispatchCenter_`.
    - **Методы (6):**
      - `addWarehouse(const Warehouse& warehouse)` — подключает складской терминал к компании;
      - `createAndQuoteOrder(Customer&, const Cargo&, const std::string& orderId, const std::string& routeCode, const Vehicle&)` — рассчитывает стоимость, применяет скидку лояльности, проверяет кредитный лимит, списывает его и добавляет заказ в расписание;
      - `executeShipmentWorkflow(const std::string& orderId, Vehicle&, Driver&, const Cargo&, const InsurancePolicy&, const std::string& routeCode, int currentYear)` — валидирует страховку, выполняет диспетчеризацию и рейс, учитывает топливо и $\text{CO}_2$, списывает расходы на ГСМ, разгружает ТС, переводит заказ в `DELIVERED` и обновляет SLA;
      - `settleOrderInvoice(const std::string& orderId, const std::string& invoiceNumber, const std::string& paymentId, Customer&)` — выставляет счёт с НДС, принимает оплату и фиксирует выручку в финансах и `ProfitAnalyzer`;
      - `runMonthlyPayroll(const std::vector<Employee*>& staff)` — выплачивает месячный ФОТ из доступного остатка сверх резерва;
      - `generateExecutiveReport()` — формирует комплексный управленческий отчёт по автопарку, складам, заказам, финансам, налогам, топливу, $\text{CO}_2$, SLA и клиентской поддержке.
    - **Ассоциации (20):** `Address`, `Fleet`, `Warehouse`, `DeliverySchedule`, `FinanceAccount`, `TaxCalculator`, `PayrollManager`, `ProfitAnalyzer`, `FuelEfficiencyMetrics`, `FleetPerformanceReport`, `CustomerSupportDesk`, `DispatchCenter`, `ShipmentOrder`, `Customer`, `Cargo`, `Vehicle`, `Driver`, `InsurancePolicy`, `Invoice`, `Employee`.

---

### Модуль 10. Иерархия собственных исключений (`include/LogisticsExceptions.h`, `src/LogisticsExceptions.cpp`)

Все **14 классов исключений** наследуются от `std::runtime_error` (через базовый класс `LogisticsException`), имеют строго `private:`-поля (всего **23 поля**) и **1 содержательный out-of-line метод** `LogisticsException::formatErrorReport()`, формирующий унифицированный отчёт формата `[CATEGORY #CODE] message`. Все остальные 23 метода классов исключений являются тривиальными `inline const noexcept`-геттерами и **не учитываются** в счётчике бизнес-поведений.

Все **13 специализированных исключений (`#2001`–`#2013`)** реально выбрасываются в бизнес-методах `src/*.cpp` и проверяются в модульных тестах через `CHECK_THROW`:

| № | Класс исключения | Код | Категория | `private`-поля | Где выбрасывается в `src/*.cpp` |
|---|---|---|---|---|---|
| 1 | **`LogisticsException`** | `#2000` | `LOGISTICS_ERROR` | `category_`, `errorCode_` (2) | Базовый класс иерархии; содержит метод `formatErrorReport()` |
| 2 | **`VehicleNotFoundException`** | `#2001` | `VEHICLE_NOT_FOUND` | `vehicleId_` (1) | `Fleet::findVehicleById`, `Fleet::findAvailableVehicleForCargo` |
| 3 | **`CargoOverloadException`** | `#2002` | `CARGO_OVERLOAD` | `actualWeightKg_`, `maxCapacityKg_` (2) | `Vehicle::loadCargo`, `DeliveryVan::loadCargo`, `Trailer::loadTrailerWeight`, `StorageRack::placeCargo`, `Logistician::optimizeCargoConsolidation` |
| 4 | **`InvalidLogisticsDataException`** | `#2003` | `INVALID_DATA` | `fieldName_` (1) | Валидация конструкторов и бизнес-методов во всех 9 доменных модулях (пустые ID, невалидные числа/`NaN`/`Inf`, выход за диапазоны, несоответствие ID и др.) |
| 5 | **`RouteUnavailableException`** | `#2004` | `ROUTE_UNAVAILABLE` | `routeCode_` (1) | `Route::estimateDurationHours`, `Dispatcher::assignRouteToDriver`, `Logistician::evaluateRouteCostEfficiency`, `ShipmentOrder::calculateEstimatedCost`, `RouteCostEstimator::estimateShipmentCost`, `DispatchCenter::findRouteByCode`, `DispatchCenter::dispatchOrder` |
| 6 | **`TemperatureViolationException`** | `#2005` | `TEMPERATURE_VIOLATION` | `actualTempC_`, `minTempC_`, `maxTempC_` (3) | `PerishableCargo::checkTemperatureCompliance`, `RefrigeratedTruck::adjustCoolingTemperature`, `RefrigeratedTruck::verifyPerishableSafety` (и транзитивно из `StorageZone::validateZoneClimate` / `storeCargoInZone` и `RefrigeratedTruck::loadCargo`) |
| 7 | **`WarehouseCapacityException`** | `#2006` | `WAREHOUSE_CAPACITY` | `warehouseCode_`, `maxCapacity_` (2) | `StorageRack::placeCargo`, `StorageZone::addRack`, `StorageZone::storeCargoInZone`, `LoadingDock::assignVehicle`, `Warehouse::receiveCargo` |
| 8 | **`DriverLicenseExpiredException`** | `#2007` | `LICENSE_EXPIRED` | `driverId_`, `licenseNumber_` (2) | `DriverLicense::validateForYear`, `Driver::assignVehicle` |
| 9 | **`InsufficientBudgetException`** | `#2008` | `INSUFFICIENT_BUDGET` | `requestedAmount_`, `availableAmount_` (2) | `Customer::chargeAccount`, `Payment::processPayment`, `PayrollManager::processPayroll`, `FinanceAccount::withdrawExpense`, `LogisticsCompany::createAndQuoteOrder` |
| 10 | **`CustomsClearanceException`** | `#2009` | `CUSTOMS_ERROR` | `declarationNumber_` (1) | `CustomsDeclaration::verifyCrossBorderCompliance` (и через `CustomsDeclaration::clearCustoms`) |
| 11 | **`MaintenanceRequiredException`** | `#2010` | `MAINTENANCE_REQUIRED` | `vehicleId_`, `odometerKm_` (2) | `Vehicle::loadCargo`, `Vehicle::driveDistance`, `LoadingDock::assignVehicle`, `Driver::assignVehicle`, `ShipmentOrder::assignResources`, `DispatchCenter::dispatchOrder` |
| 12 | **`OrderStatusException`** | `#2011` | `ORDER_STATUS_ERROR` | `orderId_`, `currentStatus_` (2) | `ShipmentOrder::assignResources`, `ShipmentOrder::transitionStatus`, `DeliverySchedule::scheduleOrder`, `DeliverySchedule::findOrderById` |
| 13 | **`HazardousMaterialViolationException`** | `#2012` | `HAZMAT_VIOLATION` | `hazardClass_` (1) | `HazardousCargo::validateAdrCompliance`, `Truck::verifyAdrCargoEligibility`, `DeliveryVan::loadCargo`, `RefrigeratedTruck::loadCargo`, `StorageZone::storeCargoInZone` |
| 14 | **`InsuranceExpiredException`** | `#2013` | `INSURANCE_EXPIRED` | `policyNumber_` (1) | `InsurancePolicy::validateActiveInYear` (и через `InsurancePolicy::calculateClaimPayout` и `LogisticsCompany::executeShipmentWorkflow`) |

---

## 6. Применение принципов ООП и паттернов проектирования

1. **Инкапсуляция:**
   - Все **315 полей** всех **69 классов** (`292` в доменных классах и `23` в исключениях) строго закрыты модификатором `private:`.
   - Доступ на чтение предоставляется через `const noexcept` inline-геттеры, а изменение состояния допускается только через валидируемые методы бизнес-логики.
   - В конструкторах и методах выполняется проверка инвариантов (в том числе защита вычислений с плавающей точкой через `std::isfinite`, контроль лимитов массы, объёма, температур, кредитных лимитов и резервов) с выбросом типизированных исключений `LogisticsException`.

2. **Наследование:**
   - Иерархия грузов (**4 ребра**): `Cargo` $\to$ `FragileCargo`, `PerishableCargo`, `HazardousCargo`, `ExpressCargo`.
   - Иерархия транспортных средств (**3 ребра**): `Vehicle` $\to$ `Truck`, `DeliveryVan`, `RefrigeratedTruck`.
   - Иерархия персонала (**4 ребра**): `Employee` $\to$ `Driver`, `Dispatcher`, `Logistician`, `Mechanic`.
   - Иерархия исключений: `std::runtime_error` $\to$ `LogisticsException` (`#2000`) $\to$ 13 прикладных исключений (`#2001`–`#2013`).

3. **Реальный полиморфизм:**
   - Виртуальные деструкторы `virtual ~Cargo() = default`, `virtual ~Vehicle() = default`, `virtual ~Employee() = default` гарантируют безопасное полиморфное удаление (в том числе через `std::vector<std::unique_ptr<Cargo>>` в `src/main.cpp` и `tests/test_logistics.cpp`).
   - Виртуальные методы с явным `override`:
     - `Cargo::calculateHandlingFee()` и `Cargo::requiresSpecialTransport()` переопределены во всех 4 подклассах грузов;
     - `Vehicle::loadCargo(const Cargo&)` и `Vehicle::calculateFuelNeeded(double)` переопределены в `Truck`, `DeliveryVan` и `RefrigeratedTruck`;
     - `Employee::calculateMonthlySalary()` переопределён в `Driver`, `Dispatcher`, `Logistician` и `Mechanic`.
   - Полиморфная диспетчеризация через базовые указатели/ссылки активно используется в `Fleet` (`std::vector<Vehicle*>`), `PayrollManager` и `LogisticsCompany::runMonthlyPayroll` (`std::vector<Employee*>`), `Warehouse`/`DispatchCenter`/`RouteCostEstimator` (`const Cargo&`, `Vehicle&`), а также при едином перехвате `catch (const LogisticsException&)`.
   - Специализированные доменные правила (проверка ADR, холодовой цепи, ограничений категорий прав и тарифов экспресс/ADR) реализованы с безопасной RTTI-проверкой через `dynamic_cast`.

4. **Композиция и агрегация:**
   - **Композиция:** `LogisticsCompany` владеет по значению подсистемами `Fleet`, `DeliverySchedule`, `FinanceAccount`, `TaxCalculator`, `PayrollManager`, `ProfitAnalyzer`, `FuelEfficiencyMetrics`, `FleetPerformanceReport`, `CustomerSupportDesk`, `DispatchCenter` и коллекцией `Warehouse`; `Warehouse` компонует `StorageZone`, `LoadingDock` и `InventoryRecord`; `Route` владеет `Address` и `Waypoint`; `Cargo` компонует `CargoDimensions`; `Driver` компонует `DriverLicense`; `Customer` компонует `Address` и `LoyaltyProgram`.
   - **Агрегация:** `Fleet` хранит невладеющие полиморфные указатели `std::vector<Vehicle*>`, а `PayrollManager` работает с внешним списком `const std::vector<Employee*>&`, не управляя временем жизни самих объектов.

5. **Паттерны проектирования:**
   - **Фасад (Facade):** `LogisticsCompany` предоставляет высокоуровневые операции (`createAndQuoteOrder`, `executeShipmentWorkflow`, `settleOrderInvoice`, `runMonthlyPayroll`, `generateExecutiveReport`), скрывая сложность координации 9 подсистем.
   - **Конечный автомат (State Machine):** строго контролируемые переходы статусов в `ShipmentOrder` (`CREATED` $\to$ `ASSIGNED` $\to$ `IN_TRANSIT` $\to$ `DELIVERED` / `CANCELLED`) и `DamageClaim` (`OPEN` $\to$ `UNDER_REVIEW` $\to$ `APPROVED` / `REJECTED`).
   - **RAII:** автоматическое управление памятью и ресурсами через стандартные контейнеры и `std::unique_ptr`.

---

## 7. Сквозной бизнес-сценарий (End-to-End Workflow)

Полный производственный цикл работы транспортно-логистической компании реализован в интерактивном приложении [src/main.cpp](src/main.cpp) (компания **«ТрансЕвроЛогистик»**) и подтверждён автоматическим интеграционным тестом `LogisticsCompanyFullEndToEndIntegrationWorkflow` в [tests/test_logistics.cpp](tests/test_logistics.cpp) (компания **«BelEuroLogistics»**):

1. **Инициализация инфраструктуры компании:**
   - В `src/main.cpp` создаётся компания **«ТрансЕвроЛогистик»** со штаб-квартирой в Минске и начальным балансом `450 000` у.е. Регистрируется автопарк (`Truck` `TRK-001` с ADR-допуском и сцепленным полуприцепом `TRL-501`, городской фургон `VAN-102`, авторефрижератор `REF-205`), терминал `WH-MSQ-01` с тремя зонами (`Z-GEN`, `Z-COLD`, `Z-ADR`), стеллажами и двумя рампами, 3 маршрута (`M1-MIN-MSK`, `E30-MIN-WAR`, `R23-MIN-GOM`) с контрольными точками, штат из 5 сотрудников (`Driver` × 2, `Dispatcher`, `Logistician`, `Mechanic`), склад запчастей и 4 разнотипных предзагруженных груза (`CRG-101`..`CRG-104`).
   - В E2E-тесте создаётся `BelEuroLogistics` (`300 000` у.е.), терминал `WH-MINSK-01` с холодной зоной `Z-COLD` ($+4^\circ\text{C}$), рефрижератор `REEF-E2E` и международный маршрут `RT-MSQ-WAW` (Минск $\to$ Брест $\to$ Варшава).
2. **Приём груза на склад и таможенное оформление:**
   - Груз принимается в подходящую зону через `Warehouse::receiveCargo(...)` (с проверкой климата для `PerishableCargo` и ADR-сертификации для `HazardousCargo`), формируется `InventoryRecord` и выполняется аудит `auditAllRecords()`. Для экспортной отправки оформляется `CustomsDeclaration::clearCustoms(...)` с расчётом пошлины.
3. **Подбор транспорта, оценка маршрута и оформление заказа:**
   - `Fleet::findAvailableVehicleForCargo(...)` автоматически подбирает подходящее ТС; `RouteCostEstimator` и `Logistician` рассчитывают себестоимость, точку безубыточности и сравнивают альтернативные маршруты.
   - `LogisticsCompany::createAndQuoteOrder(...)` применяет скидку программы лояльности клиента (`Customer::applyLoyaltyForOrder`), проверяет кредитный лимит, резервирует сумму и регистрирует `ShipmentOrder` в `DeliverySchedule` в статусе `CREATED`.
4. **Диспетчеризация, выполнение рейса и GPS-трекинг:**
   - В `src/main.cpp` выполняются предрейсовая заправка, постановка на рампу `LoadingDock`, диспетчерское назначение `Dispatcher::assignRouteToDriver(...)` и сквозной вызов `LogisticsCompany::executeShipmentWorkflow(...)`: валидация страхового полиса `InsurancePolicy`, диспетчеризация `DispatchCenter::dispatchOrder` (`CREATED` $\to$ `ASSIGNED` $\to$ `IN_TRANSIT`), пробег ТС `driveDistance`, учёт топлива и $\text{CO}_2$ в `FuelEfficiencyMetrics`, списание расходов на ГСМ из `FinanceAccount`, разгрузка, перевод заказа в `DELIVERED` и фиксация SLA в `FleetPerformanceReport`.
   - В `main.cpp` дополнительно фиксируется рабочее время по тахографу `Driver::logDrivingHours` и пошаговый журнал `ShipmentTracker` / `GPSTracker` по контрольным точкам маршрута.
5. **Биллинг с НДС и выплата ФОТ:**
   - `LogisticsCompany::settleOrderInvoice(...)` выставляет `Invoice` с НДС (`20%`), проводит `Payment` через `FinanceAccount::collectInvoicePayment(...)`, погашает задолженность клиента и отражает выручку в `ProfitAnalyzer`.
   - `LogisticsCompany::runMonthlyPayroll(...)` полиморфно рассчитывает оклады и премии всех ролей персонала и списывает ФОТ из средств сверх неснижаемого резерва.
6. **Техобслуживание, клиентская поддержка и управленческий отчёт:**
   - Механик оформляет `MaintenanceRecord`, списывает запчасти `SparePart` и возвращает ТС в строй; служба поддержки `CustomerSupportDesk` регистрирует `CustomerFeedback`, оценивает претензию `DamageClaim` с расчётом страховой выплаты по `InsurancePolicy` и рассылает очередь `NotificationService`.
   - Финальный вызов `LogisticsCompany::generateExecutiveReport()` сводит показатели всех подсистем в единый отчёт (автопарк, склады, статусы заказов, баланс и чистая прибыль после налогов, расход топлива, выбросы $\text{CO}_2$, SLA и рейтинг поддержки).

---

## 8. Руководство по консольному интерфейсу (CLI)

Интерактивное консольное приложение ([src/main.cpp](src/main.cpp)) запускается без аргументов командной строки, автоматически загружает демонстрационные данные компании **«ТрансЕвроЛогистик»** и отображает главное меню из **9 функциональных пунктов и выхода (`0`)**:

```text
Добро пожаловать в систему управления логистикой «ТрансЕвроЛогистик»!
Демонстрационные данные успешно загружены (автопарк, склад, маршруты, персонал).

========================================================================
  СИСТЕМА «ТРАНСПОРТ И ЛОГИСТИКА» — ТРАНСЕВРОЛОГИСТИК
========================================================================
  1. Просмотр автопарка, складов, маршрутов и персонала
  2. Приём нового груза на склад и проверка таможенной декларации
  3. Создание заказа, расчёт маршрута/стоимости и применение лояльности
  4. Выполнение рейса (назначение, погрузка, GPS-трекинг, доставка)
  5. Выставление и оплата счёта клиента + начисление зарплаты персоналу
  6. Техобслуживание транспорта механиком и списание запчастей
  7. Служба поддержки: отзыв клиента, претензия по повреждению и уведомления
  8. Демонстрация обработки исключений предметной области
  9. Итоговый аналитический отчёт компании (прибыль, топливо, CO2, SLA)
  0. Выход
------------------------------------------------------------------------
Выберите пункт меню (0-9):
```

### Возможности пунктов меню

- **Пункт 1** — подробный обзор баланса счёта, автопарка (все 3 типа ТС и полуприцеп), складских зон и рамп, маршрутов с контрольными точками, персонала с полиморфной зарплатой, клиента с лояльностью, страхового полиса, запчастей и грузов.
- **Пункт 2** — интерактивный приём груза любого из 5 типов (`Cargo`, `FragileCargo`, `PerishableCargo`, `HazardousCargo`, `ExpressCargo`) в выбранную зону склада с аудитом и оформлением экспортной таможенной декларации (`BY -> RU` или `BY -> PL`).
- **Пункт 3** — подбор доступного ТС, анализ консолидации и стоимости км логистом, сравнение маршрутов, применение программы лояльности и создание заказа.
- **Пункт 4** — полный цикл выполнения рейса: предрейсовая заправка, рампа, диспетчеризация, проверка страховки, пробег, учёт тахографа и рейтинг водителя, пошаговый GPS-трекинг и вывод журнала событий.
- **Пункт 5** — выставление и оплата счёта клиента с НДС 20%, а также опциональный расчёт ведомости (брутто/нетто) и выплата месячного ФОТ.
- **Пункт 6** — инспекция и плановое ТО выбранного ТС механиком со списанием запчастей со склада и списанием расходов со счёта.
- **Пункт 7** — регистрация отзыва клиента, опциональное оформление претензии по повреждению с расчётом компенсации по полису, эскалация и рассылка уведомлений.
- **Пункт 8** — автоматическая демонстрация перехвата всех **13 специализированных исключений** (`#2001`–`#2013`) через `LogisticsException::formatErrorReport()`.
- **Пункт 9** — вывод полного управленческого отчёта `generateExecutiveReport()` и детальных сводок по финансам, топливу, $\text{CO}_2$ и SLA.

Все интерактивные запросы имеют значения по умолчанию (подтверждаются клавишей `Enter`), защищены от некорректного числового ввода и корректно завершают работу при достижении `EOF`.

### Особенности автономного запуска `LogisticsApp.exe` (двойной клик в Windows)

В корневой директории `Lab3` расположен готовый автономный исполняемый файл **`LogisticsApp.exe`** (точная копия `build\Release\logistics_app.exe`), подготовленный для мгновенного запуска двойным кликом в Проводнике Windows:
- **Корректная кириллица (UTF-8):** исходный код компилируется с флагом `/utf-8`, а в `main()` под `#ifdef _WIN32` (с макросами `NOMINMAX` и `WIN32_LEAN_AND_MEAN`) выполняются `SetConsoleOutputCP(CP_UTF8)` и `SetConsoleCP(CP_UTF8)`.
- **Статический рантайм (`/MT`):** в `CMakeLists.txt` до `project(...)` заданы `cmake_policy(SET CMP0091 NEW)` и `set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")`, поэтому `LogisticsApp.exe` не требует установленных библиотек `VCRUNTIME140.dll` / `MSVCP140.dll`.
- **Защита от мгновенного закрытия окна (`_isatty`):** перед выходом из `main()` проверяется `if (_isatty(_fileno(stdin)))` — при запуске двойным кликом или из интерактивного терминала программа ждёт нажатия `Enter`, а при пакетном запуске с перенаправленным `stdin` завершается сразу с кодом `0`.

---

## 9. Модульное тестирование (`UnitTest++`)

Набор модульных и интеграционных тестов реализован в файле [tests/test_logistics.cpp](tests/test_logistics.cpp) на базе фреймворка `UnitTest++` (заголовочная версия подключена в `third_party/UnitTest++/UnitTest++.h` с автоматическим приоритетом системного `UnitTest++`, если он установлен).

### Сводные показатели тестирования и покрытия

- **Сьюты (`SUITE`):** **10** (по одному на каждый модуль проекта)
- **Тестовые сценарии (`TEST`):** **47** (результат прогона `logistics_tests.exe`: **47/47 passed**, `ctest -C Release`: **1/1 passed**, 0 предупреждений компилятора при `/W4 /utf-8 /EHsc`)
- **Всего утверждений (`CHECK*`):** **1139** (`CHECK` — **175**, `CHECK_EQUAL` — **296**, `CHECK_CLOSE` — **304**, `CHECK_THROW` — **364**)
- **Охват классов и методов:** **69/69 классов (100%)**, **210/210 out-of-line методов (100%)**, все **14 исключений** (и реальный выброс всех 13 производных бизнес-методами)
- **Инструментальное покрытие кода (`Microsoft.CodeCoverage.Console` по библиотеке `logistics_lib`):**
  - Файлы реализации `src/*.cpp`: **2086 / 2096 строк (99.52%)** (6 из 10 `.cpp` покрыты на 100.00%, минимальный файл `Warehousing.cpp` — 96.97%)
  - Заголовочные файлы `include/*.h`: **324 / 324 строк (100.00%)**
  - **Итого по библиотеке:** **2410 / 2420 строк (99.59%)** и **605 / 605 функций (100.00%)**

### Перечень всех 10 сьютов и 47 тестов

#### Сьют 1: `ExceptionsSuite` (2 теста)
1. `BaseLogisticsExceptionDefaultsAndCustom` — проверка базового `LogisticsException` (`#2000`), пользовательских категорий/кодов, `formatErrorReport()` и наследования от `std::runtime_error`.
2. `AllThirteenDerivedExceptionsPropertiesAndReport` — проверка всех 13 производных исключений (`#2001`–`#2013`), их кодов, категорий, геттеров и полиморфного перехвата по `const LogisticsException&`.

#### Сьют 2: `GeoAndRoutingSuite` (6 тестов)
3. `GeoCoordinateCalculationsAndValidation` — гаверсинус, радиус, азимут (север/восток/юг/запад), защита от `NaN`/`Inf` и невалидных границ.
4. `AddressBehaviorAndValidation` — форматирование адреса, определение международных направлений, дистанция между адресами и валидация полей.
5. `WaypointTrackingAndValidation` — отметка посещения, расчёт задержек, проверка таможенной границы и валидация параметров.
6. `TrafficMonitorIncidentsAndTravelTime` — регистрация и снятие инцидентов, множитель загруженности и оценка времени в пути.
7. `RouteWaypointsTollsAndAvailability` — добавление контрольных точек, расчёт дистанции, закрытие/открытие маршрута (`RouteUnavailableException`) и весовые дорожные сборы.
8. `GPSTrackerTelemetryBatteryAndSpeeding` — обновление телеметрии, превышение скорости, разряд батареи до потери сигнала и валидация.

#### Сьют 3: `CargoAndCustomsSuite` (8 тестов)
9. `CargoDimensionsVolumeAndContainerFit` — объём в $м^3$, объёмный вес, проверка вхождения в контейнер по всем измерениям и валидация.
10. `BaseCargoHandlingRiskAndInsurance` — базовая обработка, расчёт риска с ограничением `100.0`, снижение риска при страховании и валидация.
11. `FragileCargoSpecialHandlingAndPackaging` — надбавки за хрупкость, установка датчика удара (`+15%` к пределу вибрации) и проверка безопасности упаковки.
12. `PerishableCargoTemperatureAndShelfLife` — холодовая цепь, глубокая заморозка, контроль температур (`TemperatureViolationException`) и учёт оставшегося срока годности.
13. `HazardousCargoAdrComplianceAndSurcharge` — классы опасности ADR 1–9, проверка сертификата и обязательного конвоя (`HazardousMaterialViolationException`), покилометровая надбавка.
14. `ExpressCargoDeadlinesAndPenalties` — экспресс-обработка, слот, проверка дедлайна и расчёт штрафов за опоздание.
15. `CargoPolymorphismThroughBasePointer` — полиморфный вызов `calculateHandlingFee()` и `requiresSpecialTransport()` через `std::unique_ptr<Cargo>`.
16. `CustomsDeclarationComplianceAndClearance` — расчёт пошлин, таможенная очистка, все негативные проверки (`CustomsClearanceException`) и контроль ADR опасного груза на таможне.

#### Сьют 4: `FleetAndVehiclesSuite` (6 тестов)
17. `BaseVehicleOperationsFuelAndMaintenance` — загрузка/разгрузка, перегруз (`CargoOverloadException`), пробег, дозаправка с ограничением бака, нехватка топлива и просроченное ТО (`MaintenanceRequiredException`).
18. `TruckAdrAndTrailerBehavior` — расход топлива с полуприцепом (`+15%`), допуск ADR (`HazardousMaterialViolationException`) и валидация числа осей.
19. `DeliveryVanVolumeHazmatAndUrbanMetrics` — городской коэффициент топлива (`+8%`), расчёт остановок, контроль объёма кузова, запрет опасных грузов и въезд в центр города.
20. `RefrigeratedTruckCoolingAndPerishableSafety` — работа холодильной установки (`+12%` топлива), настройка температуры (`TemperatureViolationException`), защита скоропортящихся грузов и запрет ADR.
21. `TrailerAndVehiclePolymorphism` — сцепка/расцепка полуприцепа с тягачом, загрузка полуприцепа и полиморфный расчёт топлива через `Vehicle*`.
22. `FleetRegistrationLookupAndCargoMatching` — регистрация ТС/прицепов, суммарная грузоподъёмность, поиск по ID и автоматический подбор ТС под все типы грузов (`VehicleNotFoundException`).

#### Сьют 5: `WarehousingSuite` (5 тестов)
23. `StorageRackPlacementRemovalAndOverload` — размещение/снятие грузов, загрузка в %, переполнение полок (`WarehouseCapacityException`) и перегруз (`CargoOverloadException`).
24. `StorageZoneClimateHazmatAndCapacity` — лимит стеллажей, запрет ADR в несертифицированной зоне, температурный контроль скоропортящихся грузов и расчёт загрузки зоны.
25. `LoadingDockAssignmentAndThroughput` — закрепление ТС на рампе, конфликт занятости (`WarehouseCapacityException`), отказ неисправному ТС (`MaintenanceRequiredException`) и оценка времени погрузки.
26. `InventoryRecordStorageFeeAndInspection` — учёт часов хранения, расчёт платы, отметка инспекции и валидация.
27. `WarehouseReceivingAuditingAndDispatching` — добавление зон (запрет дубликатов), приёмка груза с контролем общей вместимости, массовый аудит и отгрузка в транспорт.

#### Сьют 6: `StaffAndMaintenanceSuite` (5 тестов)
28. `DriverLicenseValidityCategoryAndPenaltyPoints` — срок действия прав, категории тяжёлых грузовиков (`C`/`CE`/`C1E`), накопление штрафных баллов до лишения (`DriverLicenseExpiredException`).
29. `EmployeeBaseShiftsAndExperienceBonus` — управление сменами, стажевая надбавка `+2%/год` с потолком `30%` и валидация.
30. `DriverVehicleAssignmentHoursAndSafetyRating` — полиморфная зарплата с бонусами безопасности/ADR, допуск по категориям к `Truck`/`RefrigeratedTruck`/`DeliveryVan`, учёт часов тахографа и обновление рейтинга.
31. `DispatcherLogisticianMechanicAndStaffPolymorphism` — диспетчеризация и инциденты, консолидация грузов и эффективность маршрута, инспекция и ремонт ТС, полиморфный расчёт ФОТ через `Employee*`.
32. `SparePartAndMaintenanceRecordWorkflow` — списание и пополнение запчастей, оформление акта ТО, проверка ID транспорта, закрытие ремонта механиком и защита от повторного закрытия.

#### Сьют 7: `CustomersAndOrdersSuite` (5 тестов)
33. `LoyaltyProgramTiersDiscountsAndRedemption` — переходы `Bronze` $\to$ `Silver` $\to$ `Gold` $\to$ `Platinum`, расчёт скидки и списание баллов с пересчётом статуса.
34. `CustomerCreditLimitPaymentsAndLoyalty` — проверка кредитного лимита, начисление и погашение долга (`InsufficientBudgetException`), применение лояльности и валидация email.
35. `ShipmentOrderTransitionsAndCostEstimation` — все допустимые и запрещённые переходы статусов (`OrderStatusException`), назначение ресурсов, отмена и оценка стоимости (обычный и опасный груз).
36. `DeliveryScheduleCapacityLookupAndStatusCounts` — суточный лимит заказов, `non-const` и `const` перегрузки `findOrderById`, обновление статусов и подсчёт по статусам.
37. `TrackingEventAndShipmentTrackerTimelineAndGPS` — форматирование лога, детектирование задержек, хронологическая сортировка `getOrderTimeline`, завершение доставки и расчёт GPS-прогресса.

#### Сьют 8: `CustomerServiceAndCommsSuite` (2 теста)
38. `NotificationAndNotificationService` — отправка и эскалация приоритета уведомлений, защита от дубля отправки, очередь `SMS`/`Email` и пакетная рассылка.
39. `CustomerFeedbackDamageClaimAndSupportDesk` — отзывы и индекс удовлетворённости, оценка/одобрение/отклонение претензии `DamageClaim`, средний рейтинг и закрытие тикетов в `CustomerSupportDesk`.

#### Сьют 9: `FinanceAndInsuranceSuite` (3 теста)
40. `InsurancePolicyValidationPayoutAndRenewal` — проверка активности/срока полиса (`InsuranceExpiredException`), ограничение выплаты лимитом покрытия и продление полиса.
41. `InvoicePaymentAndFinanceAccount` — расчёт счёта с пенёй, валидация платежей (`InsufficientBudgetException`), зачисление выручки, контроль неснижаемого резерва и `calculateReserveRatio()`.
42. `TaxCalculatorPayrollManagerAndProfitAnalyzer` — НДС, налог на прибыль (вкл. нулевой при убытке), расчёт нетто-зарплаты и ФОТ, чистая прибыль, маржа и `generateFinancialSummary()`.

#### Сьют 10: `AnalyticsAndCompanySuite` (5 тестов)
43. `FuelEfficiencyAndFleetPerformanceMetrics` — средний расход л/100 км, затраты на ГСМ, выбросы $\text{CO}_2$, доля доставок в срок (OTD), средняя загрузка и проверка SLA.
44. `RouteCostEstimatorAllCargoTypesAndComparison` — расчёт стоимости для обычного, экспресс и опасного груза, сравнение двух маршрутов в обоих порядках и точка безубыточности.
45. `DispatchCenterRoutingDelaysAndExceptions` — регистрация и поиск маршрутов, отказ при закрытом маршруте или неисправном ТС, инцидент в коридоре и диспетчеризация заказа.
46. `LogisticsCompanyEdgeCasesAndValidation` — граничный расчёт резерва при малом балансе, пустой ФОТ, все `const`-геттеры фасада, нехватка кредитного лимита, просроченный полис и нехватка бюджета на ФОТ.
47. `LogisticsCompanyFullEndToEndIntegrationWorkflow` — сквозной интеграционный сценарий `BelEuroLogistics` от приёмки фармацевтического груза на склад до доставки, оплаты счёта с НДС, выплаты ФОТ, отзыва клиента и генерации `generateExecutiveReport()`.

---

## 10. Сборка и запуск проекта

Проект собирается с помощью стандартного **CMake 3.15+** и компилятора с поддержкой **C++17** (проверено на MSVC 2026 `/W4 /utf-8 /EHsc /MT`, поддерживаются также GCC 9+ и Clang 10+).

### Сборка через CMake (Windows / MSVC Release со статическим рантаймом `/MT`)

```powershell
# 1. Перейдите в корневую директорию лабораторной работы (Lab3)
cd "C:\Users\Рома\Desktop\Универ\ППОИС\Lab3"

# 2. Генерация проекта CMake
cmake -S . -B build

# 3. Сборка Release-конфигурации (статическая линковка /MT настроена в CMakeLists.txt)
cmake --build build --config Release
```

> **Примечание:** если `cmake` или `ctest` не добавлены в системный `PATH`, выполняйте команды из **Developer PowerShell for VS** либо указывайте полный путь к `cmake.exe` / `ctest.exe` из установки Visual Studio.

### Запуск консольного приложения

```powershell
# Вариант 1: автономный исполняемый файл в корне Lab3 (также запускается двойным кликом)
.\LogisticsApp.exe

# Вариант 2: собранный бинарный файл в директории build\Release
.\build\Release\logistics_app.exe
```

> **Совет для Windows PowerShell:** приложение само устанавливает кодовую страницу UTF-8 (`CP_UTF8`), однако при необходимости в старых консолях можно предварительно выполнить `chcp 65001`.

### Запуск модульных тестов и CTest

```powershell
# Прямой запуск исполняемого файла модульных тестов (47 тестов, 1139 проверок)
.\build\Release\logistics_tests.exe

# Запуск через CTest
ctest --test-dir build -C Release --output-on-failure
```

### Сборка на Linux / macOS (GCC / Clang, опционально с `gcov`)

```bash
# Обычная Release-сборка
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/logistics_tests
./build/logistics_app

# Сборка с флагами покрытия кода gcov (опция ENABLE_COVERAGE в CMakeLists.txt)
cmake -S . -B build-cov -DENABLE_COVERAGE=ON
cmake --build build-cov
./build-cov/logistics_tests
```

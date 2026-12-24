# Лабораторная работа №2. Крупный объектно-ориентированный проект
## Предметная область: «Информационная система управления музейным комплексом» (Museum Information System)

- **Курс:** Проектирование программного обеспечения интеллектуальных систем (ППОИС, 2 курс, 3 семестр)
- **Студент:** Пушаков Роман Дмитриевич
- **Вариант:** «Музей» (Museum)
- **Язык разработки:** C++ (стандарт C++17)

---

## 1. Введение и концепция предметной области

Предметная область **«Музей»** представляет собой комплексную автоматизированную систему учёта, хранения, экспонирования, научной реставрации, безопасности и финансово-хозяйственной деятельности современного государственного музея.

Система спроектирована с учётом реальных регламентов музейного дела и разделена на **10 функциональных модулей**:
1. **Экспонаты и коллекция (`Artifacts`)**: физические габариты, исторические эпохи, атрибуция авторов (художников, скульпторов), базовые музейные предметы и 4 полиморфные специализации: станковая живопись, монументальная скульптура, древние рукописи/фолианты и археологические раскопочные находки.
2. **Залы, витрины и микроклимат (`HallsAndClimate`)**: физические выставочные залы, специализированные датчики телеметрии (температура, влажность, освещённость в люксах, статус онлайн/офлайн), автоматические климатические установки, защитные герметичные витрины с RAII-жизненным циклом и замками, управляемое диммируемое освещение и защищённое фондохранилище (депозитарий).
3. **Складская логистика, межмузейный обмен и каталог (`StorageAndLogistics`)**: многоярусные стеллажи хранения с поэкземплярным учётом, климатические кофры для транспортировки, профили музеев-партнёров, договоры межмузейного займа/аренды, инвентарные учётные карточки и главный научный каталог коллекции.
4. **Выставочная и экскурсионная деятельность (`ExhibitionsAndEvents`)**: постоянные и временные выставки, маршруты экскурсионного следования по залам, групповые экскурсии с живым гидом, персональные электронные аудиогиды, спецмероприятия («Ночь музеев», научные лекции, закрытые приёмы) и сводное календарное расписание.
5. **Посетители, билеты и программа лояльности (`VisitorsAndTickets`)**: дифференцированная льготная политика (дети, пенсионеры, студенты, члены клуба, группы), посетители с личным балансом, номерные билеты с валидацией и возвратом, клубные карты «Друг музея» с трёхуровневой системой статусов без понижения (`Silver`, `Gold`, `Platinum`), номерки гардероба и книга отзывов.
6. **Персонал и отдел кадров (`StaffAndHR`)**: полиморфная иерархия штатных сотрудников с виртуальным клонированием (`clone()`) и дифференцированным расчётом заработной платы, научные кураторы фондов, экскурсоводы-лингвисты, художники-реставраторы, служба безопасности и штатный отдел кадров без object slicing.
7. **Реставрационная мастерская (`RestorationLab`)**: реставрационные материалы и расходники, экспертные акты осмотра технической сохранности (5-балльная шкала срочности), наряды-задания на реставрацию с атомарным выполнением и оценкой оставшихся трудозатрат, центральная мастерская с квотой одновременных задач.
8. **Система комплексной безопасности (`SecuritySystem`)**: камеры видеонаблюдения с управлением записью и контролем архива в ГБ, адресные охранно-пожарные извещатели с постановкой/снятием с охраны, электронные смарт-пропуска с пятью уровнями допуска и центральный пульт безопасности с режимом экстренной эвакуации (`Lockdown`).
9. **Финансы, билетная касса и сувенирный магазин (`FinanceAndShop`)**: расчётный счёт музея с однократным начислением субсидии, билетная касса с честным разделением наличных и безналичных платежей без двойного учёта, целевые спонсорские гранты меценатов, сувенирные товары, арт-лавка со скидками по клубным картам и центральный фасадный класс `Museum`.
10. **Иерархия исключений (`MuseumExceptions`)**: 13 собственных типизированных классов ошибок (`MuseumException` `#1000` + 12 прикладных `#1001–#1012`) с кодами, категориями и структурированными полями диагностики.

---

## 2. Архитектурные диаграммы (Mermaid)

### 2.1. Взаимодействие модулей музейного комплекса

Диаграмма строго отражает все **19** фактических межмодульных зависимостей (`#include`) между 9 доменными заголовками и их общую зависимость от базового модуля исключений `MuseumExceptions.h`:

```mermaid
flowchart TD
    subgraph DomainModules["Доменные модули (9 заголовочных файлов)"]
        F["FinanceAndShop (вкл. фасад Museum)"]
        SEC["SecuritySystem"]
        R["RestorationLab"]
        ST["StaffAndHR"]
        E["ExhibitionsAndEvents"]
        H["HallsAndClimate"]
        S["StorageAndLogistics"]
        V["VisitorsAndTickets"]
        A["Artifacts"]

        F --> A
        F --> H
        F --> S
        F --> E
        F --> V
        F --> ST
        F --> R
        F --> SEC

        H -.-> A
        S -.-> A
        E -.-> A
        E -.-> H
        ST -.-> A
        ST -.-> H
        ST -.-> E
        R -.-> A
        R -.-> ST
        SEC -.-> H
        SEC -.-> ST
    end

    EX["MuseumExceptions (13 классов исключений)"]
    DomainModules -.-> EX
```

> **Уточнение по модулю `FinanceAndShop`:** фасадный класс `Museum` напрямую использует классы из `Artifacts`, `HallsAndClimate`, `StorageAndLogistics`, `StaffAndHR`, `SecuritySystem` и собственный `MuseumBudget`, тогда как связи модуля `FinanceAndShop` с `ExhibitionsAndEvents`, `VisitorsAndTickets` и `RestorationLab` обеспечиваются классами `TicketOffice`, `DonationGrant`, `SouvenirItem` и `GiftShop`. Модули `Artifacts` и `VisitorsAndTickets` являются независимыми базовыми доменными слоями (подключают только `MuseumExceptions`).

### 2.2. Иерархия классов музейных экспонатов

```mermaid
classDiagram
    class Artifact {
        -string inventoryNumber_
        -string title_
        -int creationYear_
        -double estimatedValue_
        -double conditionPercent_
        -bool isOnDisplay_
        -Dimensions dimensions_
        -HistoricalEra era_
        +needsRestoration() bool
        +degradeCondition(double) void
        +repairCondition(double) void
        +calculateInsurancePremium(double) double
    }
    class Painting {
        -string canvasType_
        -string paintMedium_
        -bool hasProtectiveGlass_
        -double maxLightLux_
        -ArtistProfile artist_
        +isLightSafe(double) bool
        +installProtectiveGlass() void
        +evaluateArtisticValue() double
        +calculateInsurancePremium(double) double
    }
    class Sculpture {
        -string material_
        -bool requiresReinforcedFloor_
        -bool isOutdoorSafe_
        -bool isWaxed_
        -ArtistProfile artist_
        +calculateFloorLoadKgPerSqM() double
        +verifyFloorCapacity(double) bool
        +applyProtectiveWax() void
    }
    class AncientManuscript {
        -string language_
        -int pageCount_
        -string inkType_
        -bool isDigitized_
        -double maxHumidityPercent_
        +digitizeManuscript() void
        +isHumiditySafe(double) bool
        +estimateReadingHours() double
        +calculateInsurancePremium(double) double
    }
    class ArcheologicalFind {
        -string excavationSite_
        -int discoveryYear_
        -double soilDepthMeters_
        -int fragilityLevel_
        -bool isAuthenticVerified_
        +verifyAuthenticity(int) bool
        +calculateTransportRisk() double
        +yearsSinceDiscovery(int) int
        +calculateInsurancePremium(double) double
    }

    Artifact <|-- Painting
    Artifact <|-- Sculpture
    Artifact <|-- AncientManuscript
    Artifact <|-- ArcheologicalFind
```

### 2.3. Иерархия персонала музея

```mermaid
classDiagram
    class Employee {
        -string employeeId_
        -string fullName_
        -string position_
        -double baseSalary_
        -int yearsOfExperience_
        -bool isOnDuty_
        +clone() shared_ptr~Employee~
        +startShift() void
        +endShift() void
        +calculateMonthlySalary() double
    }
    class Curator {
        -string specializationEra_
        -int curatedExhibitionsCount_
        -string academicDegree_
        -vector~string~ curatedExhibitionIds_
        +clone() shared_ptr~Employee~
        +calculateMonthlySalary() double
        +canCurateArtifact(Artifact) bool
        +organizeExhibition(Exhibition, Artifact, ExhibitionHall) void
        +evaluateArtifactCondition(Artifact) bool
    }
    class TourGuide {
        -vector~string~ spokenLanguages_
        -int conductedToursCount_
        -double guideRating_
        +clone() shared_ptr~Employee~
        +calculateMonthlySalary() double
        +speaksLanguage(string) bool
        +leadGuidedTour(GuidedTour) void
        +updateRating(double) void
    }
    class Restorer {
        -string specialtyMaterial_
        -int certificationLevel_
        -int restoredItemsCount_
        +clone() shared_ptr~Employee~
        +calculateMonthlySalary() double
        +isQualifiedFor(Artifact) bool
        +performRestoration(Artifact, double) void
        +upgradeCertification() void
    }
    class SecurityGuard {
        -int assignedHallNumber_
        -string licenseNumber_
        -bool hasRadio_
        -int resolvedIncidentsCount_
        +clone() shared_ptr~Employee~
        +calculateMonthlySalary() double
        +assignToHall(ExhibitionHall) void
        +inspectDisplayCase(DisplayCase) void
        +respondToIncident() void
    }

    Employee <|-- Curator
    Employee <|-- TourGuide
    Employee <|-- Restorer
    Employee <|-- SecurityGuard
```

### 2.4. Иерархия собственных классов исключений

```mermaid
classDiagram
    class std_runtime_error
    class MuseumException {
        -string category_
        -int errorCode_
        +category() string
        +errorCode() int
        +formatErrorReport() string
    }
    class ArtifactNotFoundException {
        -string inventoryNumber_
        +inventoryNumber() string
    }
    class InvalidArtifactDataException
    class HallOvercapacityException {
        -int maxCapacity_
        +maxCapacity() int
    }
    class ClimateOutOfRangeException {
        -double actualValue_
        -double allowedLimit_
        +actualValue() double
        +allowedLimit() double
    }
    class TicketSoldOutException
    class InvalidTicketException
    class InsufficientFundsException {
        -double requiredAmount_
        -double availableBalance_
        +requiredAmount() double
        +availableBalance() double
    }
    class RestorationRequiredException {
        -double currentCondition_
        +currentCondition() double
    }
    class SecurityBreachException
    class StaffNotAvailableException
    class ExhibitionClosedException
    class LoanAgreementViolationException

    std_runtime_error <|-- MuseumException
    MuseumException <|-- ArtifactNotFoundException
    MuseumException <|-- InvalidArtifactDataException
    MuseumException <|-- HallOvercapacityException
    MuseumException <|-- ClimateOutOfRangeException
    MuseumException <|-- TicketSoldOutException
    MuseumException <|-- InvalidTicketException
    MuseumException <|-- InsufficientFundsException
    MuseumException <|-- RestorationRequiredException
    MuseumException <|-- SecurityBreachException
    MuseumException <|-- StaffNotAvailableException
    MuseumException <|-- ExhibitionClosedException
    MuseumException <|-- LoanAgreementViolationException
```

---

## 3. Сводная статистика соответствия требованиям

| Показатель | Требование по заданию | Фактически в проекте | Превышение |
|---|---|---|---|
| **Всего классов** | не менее 50 | **65 классов** (52 доменных + 13 исключений) | **+30%** |
| **Количество полей (`private`)** | не менее 150 | **267 полей** (258 доменных + 9 в исключениях; 100% `private`) | **+78%** |
| **Уникальные поведения (строго без геттеров/сеттеров, ctor/dtor и `clone()`)** | не менее 100 | **183 бизнес-метода** (182 доменных + 1 `MuseumException::formatErrorReport()`; дополнительно 5 полиморфных `clone()`, 238 inline-геттеров/сеттеров и 9 геттеров исключений учтены отдельно) | **+83%** |
| **Ассоциации между классами (чистые, без наследования)** | не менее 30 | **69 направленных уникальных связей** через поля и бизнес-методы без самоассоциаций (**70** с `Dimensions -> Dimensions`, из них **26** — через поля; отдельно **8** связей наследования доменных классов и **13** исключений) | **+130%** |
| **Собственные классы исключений** | не менее 12 | **13 классов исключений** (`MuseumException` `#1000` + 12 прикладных `#1001–#1012`) | **+8%** |
| **Тестовое покрытие (`UnitTest++`)** | $> 90\%$ | **50 тестов** (**975** проверок `CHECK*`), **100% pass**, реальное бинарное строковое покрытие **99.89%** (`1751/1753`: `src/*.cpp` — `1510/1512 = 99.87%`, `include/*.h` — `241/241 = 100.00%`, измерено через Visual Studio `Microsoft.CodeCoverage.Console`) | **Выполнено** |

---

## 4. Сводная таблица классов (по формату методички)

Формат строки: `Класс | число private-полей | число содержательных бизнес-методов | Наследование | Чистые ассоциации (через поля и бизнес-методы)`.

> **Методология подсчёта:** в столбце «Методы» учитываются только содержательные out-of-line бизнес-методы без конструкторов/деструкторов, 238 inline-геттеров/сеттеров, 9 геттеров исключений и 5 служебных методов полиморфного клонирования `clone()` (у `Employee`, `Curator`, `TourGuide`, `Restorer`, `SecurityGuard`). Наследование вынесено в отдельный столбец и не смешивается с чистыми ассоциациями (`69` направленных связей без самоассоциаций, `70` с `Dimensions -> Dimensions`).

| Класс | Поля | Методы | Наследование | Ассоциации (чистые) |
|---|---|---|---|---|
| **Dimensions** | 4 | 3 | — | Dimensions *(самоассоциация)* |
| **HistoricalEra** | 4 | 3 | — | — |
| **ArtistProfile** | 5 | 3 | — | HistoricalEra |
| **Artifact** | 8 | 4 | — | Dimensions, HistoricalEra |
| **Painting** | 5 | 4 | Artifact | ArtistProfile |
| **Sculpture** | 5 | 3 | Artifact | ArtistProfile |
| **AncientManuscript** | 5 | 4 | Artifact | — |
| **ArcheologicalFind** | 5 | 4 | Artifact | — |
| **ClimateSensor** | 5 | 4 | — | — |
| **ClimateControlUnit** | 5 | 3 | — | ClimateSensor, AncientManuscript, Painting |
| **DisplayCase** | 6 | 5 | — | Dimensions, Artifact |
| **LightingSystem** | 5 | 3 | — | — |
| **ExhibitionHall** | 7 | 4 | — | Sculpture |
| **StorageVault** | 5 | 4 | — | Artifact, ClimateControlUnit |
| **StorageRack** | 6 | 3 | — | Artifact |
| **TransportCrate** | 5 | 3 | — | Dimensions, Artifact |
| **PartnerMuseum** | 5 | 3 | — | — |
| **LoanAgreement** | 6 | 3 | — | PartnerMuseum, Artifact |
| **CatalogEntry** | 5 | 3 | — | — |
| **CollectionCatalog** | 3 | 4 | — | CatalogEntry, Artifact |
| **Exhibition** | 7 | 4 | — | Artifact, ExhibitionHall |
| **ExcursionRoute** | 4 | 3 | — | ExhibitionHall |
| **GuidedTour** | 6 | 4 | — | ExcursionRoute |
| **AudioGuideDevice** | 5 | 4 | — | — |
| **SpecialEvent** | 6 | 3 | — | — |
| **ExhibitionSchedule** | 3 | 4 | — | Exhibition, SpecialEvent |
| **DiscountPolicy** | 5 | 3 | — | — |
| **Visitor** | 6 | 3 | — | — |
| **Ticket** | 6 | 3 | — | Visitor |
| **MembershipCard** | 5 | 4 | — | — |
| **CloakroomTag** | 4 | 3 | — | Visitor |
| **VisitorFeedback** | 5 | 3 | — | — |
| **Employee** | 6 | 3 | — | — |
| **Curator** | 4 | 4 | Employee | Artifact, Exhibition, ExhibitionHall |
| **TourGuide** | 3 | 4 | Employee | GuidedTour |
| **Restorer** | 3 | 4 | Employee | Artifact |
| **SecurityGuard** | 4 | 4 | Employee | ExhibitionHall, DisplayCase |
| **HRDepartment** | 3 | 4 | — | Employee |
| **RestorationMaterial** | 4 | 3 | — | — |
| **ConditionReport** | 5 | 3 | — | — |
| **RestorationTask** | 6 | 3 | — | Artifact, Restorer, RestorationMaterial |
| **RestorationWorkshop** | 4 | 3 | — | RestorationTask, Artifact, Restorer, RestorationMaterial |
| **SecurityCamera** | 5 | 4 | — | — |
| **AlarmTrigger** | 4 | 4 | — | SecurityGuard |
| **AccessBadge** | 4 | 3 | — | StorageVault |
| **SecurityControlCenter** | 4 | 4 | — | SecurityCamera, AlarmTrigger, ExhibitionHall, SecurityGuard |
| **MuseumBudget** | 6 | 4 | — | — |
| **TicketOffice** | 4 | 3 | — | DiscountPolicy, Visitor, Exhibition, ExhibitionHall, Ticket, MuseumBudget |
| **DonationGrant** | 5 | 3 | — | MuseumBudget, RestorationTask |
| **SouvenirItem** | 5 | 3 | — | MembershipCard |
| **GiftShop** | 4 | 3 | — | SouvenirItem, Visitor, MuseumBudget, MembershipCard |
| **Museum** | 9 | 5 | — | CollectionCatalog, StorageVault, MuseumBudget, HRDepartment, SecurityControlCenter, ExhibitionHall, Artifact |
| **Исключения (13 классов)** | 9 | 1 *(+ 9 геттеров)* | `std::runtime_error` (`MuseumException` + 12 прикладных) | — |
| **Итого (65 классов)** | **267** | **183** *(+ 5 `clone()`, 238 + 9 геттеров)* | **8 доменных + 13 исключений** | **69 без самосвязей (70 с `Dimensions`)** |

---

## 5. Подробное описание каждого модуля и классов

### Модуль 1. Экспонаты и коллекция (`include/Artifacts.h`, `src/Artifacts.cpp`)

1. **`Dimensions`**
   - **Назначение:** Описывает трёхмерные габариты ($W \times H \times D$ в см) и массу (в кг) предмета или внутреннего пространства витрины/кофра с обязательной проверкой строгой положительности параметров.
   - **Поля (4):** `widthCm_`, `heightCm_`, `depthCm_`, `weightKg_`.
   - **Методы (3):**
     - `calculateVolumeCubicMeters()` — вычисляет объём в $м^3$;
     - `calculateFootprintAreaSqMeters()` — вычисляет площадь опоры (основания) в $м^2$;
     - `fitsWithin(const Dimensions& maxBounds)` — проверяет вхождение по всем четырём параметрам.
   - **Ассоциации:** `Dimensions` *(самоассоциация)*.

2. **`HistoricalEra`**
   - **Назначение:** Характеризует историко-культурную эпоху создания предмета (границы `[startYear_, endYear_]` и регион).
   - **Поля (4):** `name_`, `startYear_`, `endYear_`, `region_`.
   - **Методы (3):**
     - `containsYear(int year)` — проверяет попадание года в замкнутый интервал `[startYear_, endYear_]`;
     - `durationYears()` — вычисляет хронологическую протяжённость эпохи (`endYear_ - startYear_`);
     - `isAncient()` — определяет принадлежность к древности (`endYear_ <= 500` г. н.э.).

3. **`ArtistProfile`**
   - **Назначение:** Профиль мастера/автора (художника, скульптора, переписчика).
   - **Поля (5):** `fullName_`, `nationality_`, `birthYear_`, `deathYear_`, `artMovement_`.
   - **Методы (3):**
     - `wasActiveInYear(int year)` — проверяет творческую активность автора в интервале `[birthYear_ + 14, deathYear_]`;
     - `lifespanYears()` — рассчитывает продолжительность жизни автора;
     - `matchesEra(const HistoricalEra& era)` — проверяет хронологическое пересечение годов жизни мастера с эпохой.
   - **Ассоциации:** `HistoricalEra`.

4. **`Artifact`**
   - **Назначение:** Базовый полиморфный класс музейного предмета с виртуальным деструктором и виртуальным расчётом страховки.
   - **Поля (8):** `inventoryNumber_`, `title_`, `creationYear_`, `estimatedValue_`, `conditionPercent_`, `isOnDisplay_`, `dimensions_`, `era_`.
   - **Методы (4):**
     - `needsRestoration()` — возвращает `true`, если сохранность упала ниже критических `40%`;
     - `degradeCondition(double wearPoints)` — моделирует износ/повреждение предмета (до нижней границы `0%`);
     - `repairCondition(double restoredPoints)` — повышает уровень сохранности после реставрации (до верхней границы `100%`);
     - `virtual calculateInsurancePremium(double annualRate)` — рассчитывает годовой страховой взнос с повышающим коэффициентом `1.35` для древних эпох (`era_.isAncient()`).
   - **Ассоциации:** `Dimensions`, `HistoricalEra`.

5. **`Painting` (наследник `Artifact`)**
   - **Назначение:** Станковая и настенная живопись.
   - **Поля (5):** `canvasType_`, `paintMedium_`, `hasProtectiveGlass_`, `maxLightLux_`, `artist_`.
   - **Методы (4):**
     - `isLightSafe(double currentLux)` — проверяет безопасность уровня освещённости (`>= 0`; антибликовое стекло увеличивает допустимый порог `maxLightLux_` на `+25%`);
     - `installProtectiveGlass()` — устанавливает антибликовое защитное стекло;
     - `evaluateArtisticValue()` — оценивает художественную стоимость с поправкой на технику письма (`1.15` для `Oil`, `1.05` для прочих) и сохранность полотна;
     - `calculateInsurancePremium(double annualRate) override` — переопределяет страховой взнос (`*0.90` с защитным стеклом, `*1.15` без стекла).
   - **Наследование:** `Artifact`. **Ассоциации:** `ArtistProfile`.

6. **`Sculpture` (наследник `Artifact`)**
   - **Назначение:** Скульптурные произведения из камня, бронзы, дерева.
   - **Поля (5):** `material_`, `requiresReinforcedFloor_`, `isOutdoorSafe_`, `isWaxed_`, `artist_`.
   - **Методы (3):**
     - `calculateFloorLoadKgPerSqM()` — рассчитывает удельную статическую нагрузку на перекрытие (`weightKg / max(0.01, footprintArea)`, кг/$м^2$);
     - `verifyFloorCapacity(double maxLoadKgPerSqM)` — проверяет, выдержит ли перекрытие зала данную скульптуру;
     - `applyProtectiveWax()` — разрешает размещение на открытом воздухе и однократно повышает сохранность на `+5%` (повторный вызов идемпотентен благодаря флагу `isWaxed_`).
   - **Наследование:** `Artifact`. **Ассоциации:** `ArtistProfile`.

7. **`AncientManuscript` (наследник `Artifact`)**
   - **Назначение:** Рукописные свитки, пергаменты, инкунабулы.
   - **Поля (5):** `language_`, `pageCount_`, `inkType_`, `isDigitized_`, `maxHumidityPercent_`.
   - **Методы (4):**
     - `digitizeManuscript()` — выполняет цифровое сканирование (`isDigitized_ = true`) и однократно повышает сохранность на `+3%`;
     - `isHumiditySafe(double currentHumidity)` — контролирует допустимый диапазон относительной влажности `[30%, maxHumidityPercent_]` (по умолчанию верхний предел `55%`, настраивается в `[30%, 100%]`);
     - `estimateReadingHours()` — оценивает трудозатраты научного перевода (15 страниц в час);
     - `calculateInsurancePremium(double annualRate) override` — переопределяет страховой взнос (`*0.95` для оцифрованной рукописи, `*1.20` для неоцифрованной).
   - **Наследование:** `Artifact`.

8. **`ArcheologicalFind` (наследник `Artifact`)**
   - **Назначение:** Археологические находки полевых раскопок.
   - **Поля (5):** `excavationSite_`, `discoveryYear_`, `soilDepthMeters_`, `fragilityLevel_`, `isAuthenticVerified_`.
   - **Методы (4):**
     - `verifyAuthenticity(int carbonDatingYear)` — сверяет радиоуглеродную датировку с годом создания (допуск `±150` лет);
     - `calculateTransportRisk()` — рассчитывает интегральный риск перевозки в `[0.0, 1.0]` по хрупкости и сохранности;
     - `yearsSinceDiscovery(int currentYear)` — возвращает число лет музейного хранения с момента раскопок (`>= 0`);
     - `calculateInsurancePremium(double annualRate) override` — переопределяет страховой взнос с поправкой на хрупкость: `base * (1.0 + 0.05 * fragilityLevel_)`.
   - **Наследование:** `Artifact`.

---

### Модуль 2. Залы, витрины и микроклимат (`include/HallsAndClimate.h`, `src/HallsAndClimate.cpp`)

9. **`ClimateSensor`**
   - **Назначение:** Электронный датчик телеметрии температуры, влажности и освещённости в зале.
   - **Поля (5):** `sensorId_`, `temperatureCelsius_`, `humidityPercent_`, `lightLux_`, `isOnline_`.
   - **Методы (4):**
     - `updateReadings(double tempC, double humidity, double lux)` — обновляет показания с валидацией физических границ и переводит датчик в `online`;
     - `isWithinNorms(double minTemp, double maxTemp, double maxHumidity, double maxLux)` — проверяет, что датчик в сети (`isOnline_ == true`) и все параметры лежат в заданных нормах;
     - `calibrateSensor()` — сбрасывает датчик к эталонным музейным нормам (`20.0 °C`, `45.0%`, `120.0 лк`) и переводит в `online`;
     - `disconnectSensor()` — переводит датчик в автономный (`offline`) режим при техобслуживании или обрыве связи.

10. **`ClimateControlUnit`**
    - **Назначение:** Прецизионная система кондиционирования и влагорегуляции.
    - **Поля (5):** `unitId_`, `targetTempCelsius_`, `targetHumidityPercent_`, `maxLightLux_`, `isActive_`.
    - **Методы (3):**
      - `adjustToSensor(ClimateSensor& sensor)` — активирует установку и приводит показания датчика к целевым значениям (свет = `0.8 * maxLightLux_`);
      - `verifyArtifactSafety(const AncientManuscript&, const ClimateSensor&)` — валидирует влажность рукописи (при нарушении бросает `ClimateOutOfRangeException` с точным пределом: `30.0%` снизу или `maxHumidityPercent()` сверху);
      - `verifyPaintingLight(const Painting&, const ClimateSensor&)` — валидирует освещённость полотна с учётом коэффициента защитного стекла (`*1.25`).
    - **Ассоциации:** `ClimateSensor`, `AncientManuscript`, `Painting`.

11. **`DisplayCase`**
    - **Назначение:** Герметичная бронированная музейная витрина с RAII Rule of 5 (деструктор автоматически снимает `isOnDisplay`, копирование удалено, перемещение `noexcept`).
    - **Поля (6):** `caseId_`, `maxDimensions_`, `hasAlarm_`, `isHermetic_`, `isLocked_`, `placedArtifact_`.
    - **Методы (5):**
      - `mountArtifact(Artifact&)` — монтирует экспонат в незапертую и пустую витрину с проверкой сохранности (`>= 40%`) и габаритов;
      - `unmountArtifact()` — извлекает экспонат из разблокированной витрины и снимает флаг `isOnDisplay` (на запертой витрине бросает `SecurityBreachException`);
      - `lockCase()` — запирает защитный замок витрины;
      - `unlockCase()` — разблокирует защитный замок витрины;
      - `isSuitableForFragile()` — возвращает `true`, если витрина одновременно герметична и оснащена сигнализацией.
    - **Ассоциации:** `Dimensions`, `Artifact`.

12. **`LightingSystem`**
    - **Назначение:** Светодиодная система освещения зала с пропорциональным диммированием.
    - **Поля (5):** `systemId_`, `lampCount_`, `currentLux_`, `maxLux_`, `dimmingPercent_`.
    - **Методы (3):**
      - `setDimming(int percent)` — устанавливает яркость в `[0..100%]` и пересчитывает `currentLux_` пропорционально базовой максимальной освещённости `maxLux_`;
      - `calculatePowerConsumptionWatts()` — вычисляет мощность системы (`lampCount_ * 18.0 * dimmingPercent_ / 100`);
      - `activateNightMode()` — переводит освещение в ночной дежурный режим (`15%` от `maxLux_`).

13. **`ExhibitionHall`**
    - **Назначение:** Выставочный зал музея с контролем вместимости и прочности перекрытий.
    - **Поля (7):** `hallNumber_`, `hallName_`, `floorNumber_`, `areaSqMeters_`, `maxVisitors_`, `currentVisitors_`, `maxFloorLoadKgPerSqM_`.
    - **Методы (4):** `admitVisitors(int)`, `evacuateVisitors()`, `canAccommodateSculpture(const Sculpture&)`, `calculateOccupancyPercent()`.
    - **Ассоциации:** `Sculpture`.

14. **`StorageVault`**
    - **Назначение:** Защищённый депозитарий (фондохранилище) для неэкспонируемых предметов с защитой от дубликатов.
    - **Поля (5):** `vaultId_`, `maxCapacity_`, `securityLevel_`, `climateUnit_`, `storedArtifacts_`.
    - **Методы (4):** `depositArtifact(Artifact&)`, `withdrawArtifact(const string&)`, `containsArtifact(const string&)`, `calculateTotalStoredValue()`.
    - **Ассоциации:** `Artifact`, `ClimateControlUnit`.

---

### Модуль 3. Логистика, межмузейный обмен и каталог (`include/StorageAndLogistics.h`, `src/StorageAndLogistics.cpp`)

15. **`StorageRack`**
    - **Назначение:** Многоярусный грузовой стеллаж фондохранилища с поэкземплярным учётом инвентарных номеров и контролем суммарной массы.
    - **Поля (6):** `rackCode_`, `shelfCount_`, `maxWeightKg_`, `currentWeightKg_`, `storedCount_`, `storedArtifactIds_`.
    - **Методы (3):**
      - `placeOnShelf(const Artifact&)` — размещает экспонат с проверкой лимита массы и отсутствия дубликата в `storedArtifactIds_`;
      - `removeFromShelf(const Artifact&)` — снимает конкретный экспонат со стеллажа по инвентарному номеру (`ArtifactNotFoundException`, если отсутствует);
      - `remainingWeightCapacityKg()` — возвращает остаточный запас грузоподъёмности.
    - **Ассоциации:** `Artifact`.

16. **`TransportCrate`**
    - **Назначение:** Ударопрочный климатический транспортировочный кофр.
    - **Поля (5):** `crateId_`, `innerBounds_`, `isShockproof_`, `isClimateSealed_`, `packedArtifactId_`.
    - **Методы (3):** `packArtifact(const Artifact&)`, `unpackArtifact()`, `calculateGrossWeightKg(const Artifact&)` (масса предмета + `18 кг` тары + `7 кг` при ударопрочности).
    - **Ассоциации:** `Dimensions`, `Artifact`.

17. **`PartnerMuseum`**
    - **Назначение:** Профиль зарубежного или регионального музея-партнёра.
    - **Поля (5):** `partnerName_`, `country_`, `city_`, `reliabilityRating_`, `isVerifiedPartner_`.
    - **Методы (3):** `isEligibleForHighValueLoan(double)` (верификация + рейтинг `>= 80` для предметов `>= 50 000`, иначе `>= 50`), `upgradeRating(double)`, `penalizeRating(double)`.

18. **`LoanAgreement`**
    - **Назначение:** Юридический контракт временной передачи экспоната на выставку партнёра с синхронизацией рейтинга при возврате.
    - **Поля (6):** `agreementId_`, `artifactId_`, `durationDays_`, `insuranceDeposit_`, `isReturned_`, `partner_`.
    - **Методы (3):**
      - `validateLoanForArtifact(const Artifact&)` — проверяет совпадение ID, сохранность (`>= 40%`), допуск партнёра и страховой залог (`>= 20%`);
      - `completeReturn(PartnerMuseum&, bool damagedOnReturn)` — однократно закрывает договор, проверяет совпадение партнёра и обновляет рейтинг (`+3` без повреждений, `-15` при повреждении) как у внешнего объекта, так и у внутренней копии;
      - `calculateDailyFee()` — рассчитывает суточную плату (`insuranceDeposit_ * 0.005 / durationDays_`).
    - **Ассоциации:** `PartnerMuseum`, `Artifact`.

19. **`CatalogEntry`**
    - **Назначение:** Научная карточка главного каталога коллекции.
    - **Поля (5):** `entryCode_`, `artifactId_`, `hallNumber_`, `scientificDescription_`, `isPublishedOnline_`.
    - **Методы (3):** `publishToOnlineCatalog()`, `relocateToHall(int)` (с проверкой `> 0`), `matchesSearchQuery(const string&)`.

20. **`CollectionCatalog`**
    - **Назначение:** Главный электронный каталог собрания музея с контролем уникальности инвентарных номеров.
    - **Поля (3):** `catalogTitle_`, `lastUpdatedYear_`, `entries_`.
    - **Методы (4):** `registerArtifact(const Artifact&, int, const string&, bool)`, `findEntryByArtifactId(const string&)`, `searchEntries(const string&)`, `countPublishedEntries()`.
    - **Ассоциации:** `CatalogEntry`, `Artifact`.

---

### Модуль 4. Выставки, экскурсии и мероприятия (`include/ExhibitionsAndEvents.h`, `src/ExhibitionsAndEvents.cpp`)

21. **`Exhibition`**
    - **Назначение:** Тематическая постоянная или временная музейная выставка.
    - **Поля (7):** `exhibitionId_`, `title_`, `theme_`, `baseTicketPrice_`, `isTemporary_`, `isOpen_`, `artifactIds_`.
    - **Методы (4):** `addExhibit(const Artifact&, const ExhibitionHall&)`, `openExhibition()`, `closeExhibition()`, `calculateExhibitionPrice(bool isVip)` (`*1.25` для временных, `*1.60` для VIP).
    - **Ассоциации:** `Artifact`, `ExhibitionHall`.

22. **`ExcursionRoute`**
    - **Назначение:** Маршрут движения посетителей по залам.
    - **Поля (4):** `routeId_`, `routeTitle_`, `durationMinutes_`, `hallSequence_`.
    - **Методы (3):** `appendHallStop(const ExhibitionHall&, int)` (минимум 5 мин на зал), `includesHall(int)`, `estimateWalkingDistanceMeters()` (`120 м` на остановку).
    - **Ассоциации:** `ExhibitionHall`.

23. **`GuidedTour`**
    - **Назначение:** Организованная экскурсионная группа с живым гидом.
    - **Поля (6):** `tourId_`, `language_`, `maxParticipants_`, `currentParticipants_`, `isCompleted_`, `route_`.
    - **Методы (4):** `enrollParticipant()`, `cancelParticipant()`, `conductTour()`, `availableSpots()`.
    - **Ассоциации:** `ExcursionRoute`.

24. **`AudioGuideDevice`**
    - **Назначение:** Аппаратный персональный аудиогид.
    - **Поля (5):** `deviceId_`, `batteryPercent_`, `selectedLanguage_`, `isRented_`, `loadedTracksCount_`.
    - **Методы (4):** `rentToVisitor(const string&)`, `playTrack(int)` (разряд `max(1, trackMinutes / 2)%`), `returnAndCharge()`, `needsCharging()` (`< 20%`).

25. **`SpecialEvent`**
    - **Назначение:** Культурно-массовое мероприятие («Ночь музеев», конференция, лекция).
    - **Поля (6):** `eventId_`, `eventName_`, `eventType_`, `maxGuests_`, `registeredGuests_`, `entryFee_`.
    - **Методы (3):** `registerGuest()`, `calculateExpectedRevenue()`, `isSoldOut()`.

26. **`ExhibitionSchedule`**
    - **Назначение:** Календарное расписание экспозиций и спецмероприятий на год.
    - **Поля (3):** `calendarYear_`, `activeExhibitions_`, `plannedEvents_`.
    - **Методы (4):**
      - `scheduleExhibition(const Exhibition&)` — включает выставку в календарь (с проверкой уникальности ID);
      - `scheduleEvent(const SpecialEvent&)` — включает спецмероприятие в календарь (с проверкой уникальности ID);
      - `openScheduledExhibition(const string& exhibitionId)` — открывает запланированную выставку по ID (`ArtifactNotFoundException` / `ExhibitionClosedException`);
      - `countOpenExhibitions()` — подсчитывает число открытых выставок в расписании.
    - **Ассоциации:** `Exhibition`, `SpecialEvent`.

---

### Модуль 5. Посетители, билеты и программа лояльности (`include/VisitorsAndTickets.h`, `src/VisitorsAndTickets.cpp`)

27. **`DiscountPolicy`**
    - **Назначение:** Тарификатор и стратегия расчёта льготных и групповых скидок.
    - **Поля (5):** `studentDiscount_`, `seniorDiscount_`, `childDiscount_`, `groupThreshold_`, `groupDiscount_`.
    - **Методы (3):** `calculateDiscountPercent(int, bool, bool)` (дети `<= 14` — `50%`, пенсионеры `>= 60` — `40%`, студенты — `30%`, `+15%` членам клуба, потолок `70%`), `applyGroupDiscount(double, int)`, `applyDiscount(double, double)`.

28. **`Visitor`**
    - **Назначение:** Профиль посетителя музея с кошельком.
    - **Поля (6):** `visitorId_`, `fullName_`, `age_`, `isStudent_`, `walletBalance_`, `hasMembership_`.
    - **Методы (3):** `payAmount(double)`, `topUpWallet(double)`, `isEligibleForConcession()`.

29. **`Ticket`**
    - **Назначение:** Номерной входной билет с привязкой к посетителю и выставке.
    - **Поля (6):** `ticketNumber_`, `visitorId_`, `exhibitionId_`, `finalPrice_`, `isUsed_`, `isRefunded_`.
    - **Методы (3):** `validateAndUse(const string&)`, `refundTicket(Visitor&)`, `isValidForExhibition(const string&)`.
    - **Ассоциации:** `Visitor`.

30. **`MembershipCard`**
    - **Назначение:** Накопительная бонусная клубная карта «Друг музея» без понижения достигнутого статуса при списании баллов.
    - **Поля (5):** `cardNumber_`, `holderVisitorId_`, `tierName_`, `loyaltyPoints_`, `isActive_`.
    - **Методы (4):** `accruePoints(double)` (`5` баллов за единицу трат), `redeemPoints(int)` (`0.10` за балл), `upgradeTierIfEligible()` (`Silver -> Gold >= 500 -> Platinum >= 1500` без даунгрейда), `deactivateCard()`.

31. **`CloakroomTag`**
    - **Назначение:** Номерок гардероба с привязкой к владельцу.
    - **Поля (4):** `tagNumber_`, `visitorId_`, `itemsCount_`, `isOccupied_`.
    - **Методы (3):** `acceptItems(const Visitor&, int)`, `releaseItems(const Visitor&)`, `clearTag()`.
    - **Ассоциации:** `Visitor`.

32. **`VisitorFeedback`**
    - **Назначение:** Электронный отзыв в книге предложений (оценка 1–5 звёзд).
    - **Поля (5):** `feedbackId_`, `visitorName_`, `exhibitionId_`, `ratingStars_`, `comment_`.
    - **Методы (3):** `isPositive()` (`>= 4`), `requiresManagerAttention()` (`<= 2`), `formatSummary()`.

---

### Модуль 6. Персонал и отдел кадров (`include/StaffAndHR.h`, `src/StaffAndHR.cpp`)

33. **`Employee`**
    - **Назначение:** Базовый полиморфный класс штатного сотрудника музея с виртуальным клонированием `clone()`.
    - **Поля (6):** `employeeId_`, `fullName_`, `position_`, `baseSalary_`, `yearsOfExperience_`, `isOnDuty_`.
    - **Методы (3 бизнес-метода + `clone()`):**
      - `startShift()` / `endShift()` — открытие и закрытие рабочей смены;
      - `virtual calculateMonthlySalary()` — базовый оклад с надбавкой `+3%` за год стажа (максимум `+60%`);
      - `virtual clone()` — служебный виртуальный конструктор копии (`std::shared_ptr<Employee>`).

34. **`Curator` (наследник `Employee`)**
    - **Назначение:** Хранитель фонда, научный куратор коллекций.
    - **Поля (4):** `specializationEra_`, `curatedExhibitionsCount_`, `academicDegree_`, `curatedExhibitionIds_`.
    - **Методы (4 бизнес-метода + `clone() override`):**
      - `calculateMonthlySalary() override` — базовый оклад + надбавка за учёную степень (`+300` за `PhD`/`Doctor`, `+150` за другую непустую степень) + `+150` за каждую уникальную организованную выставку;
      - `canCurateArtifact(const Artifact&)` — проверка специализации эпохи (или `"Universal"`);
      - `organizeExhibition(Exhibition&, const Artifact&, const ExhibitionHall&)` — размещает экспонат на выставке и учитывает каждую уникальную выставку в `curatedExhibitionIds_` не более одного раза;
      - `evaluateArtifactCondition(const Artifact&)` — подтверждает пригодность экспоната к экспонированию.
    - **Наследование:** `Employee`. **Ассоциации:** `Artifact`, `Exhibition`, `ExhibitionHall`.

35. **`TourGuide` (наследник `Employee`)**
    - **Назначение:** Штатный экскурсовод-лингвист.
    - **Поля (3):** `spokenLanguages_`, `conductedToursCount_`, `guideRating_`.
    - **Методы (4 бизнес-метода + `clone() override`):**
      - `calculateMonthlySalary() override` — базовый оклад + `+100` за каждый рабочий язык + `(guideRating_ - 1.0) * 50`;
      - `speaksLanguage(const string&)`, `leadGuidedTour(GuidedTour&)`, `updateRating(double)`.
    - **Наследование:** `Employee`. **Ассоциации:** `GuidedTour`.

36. **`Restorer` (наследник `Employee`)**
    - **Назначение:** Художник-реставратор с квалификационным разрядом 1–5.
    - **Поля (3):** `specialtyMaterial_`, `certificationLevel_`, `restoredItemsCount_`.
    - **Методы (4 бизнес-метода + `clone() override`):**
      - `calculateMonthlySalary() override` — базовый оклад + `baseSalary() * (certificationLevel_ * 0.05)`;
      - `isQualifiedFor(const Artifact&)` (разряд `>= 4` для шедевров `>= 100 000`), `performRestoration(Artifact&, double)`, `upgradeCertification()`.
    - **Наследование:** `Employee`. **Ассоциации:** `Artifact`.

37. **`SecurityGuard` (наследник `Employee`)**
    - **Назначение:** Сотрудник внутренней службы безопасности.
    - **Поля (4):** `assignedHallNumber_`, `licenseNumber_`, `hasRadio_`, `resolvedIncidentsCount_`.
    - **Методы (4 бизнес-метода + `clone() override`):**
      - `calculateMonthlySalary() override` — базовый оклад + `+10%` от `baseSalary()` за опасность + `+100` за рацию + `+50` за каждый отработанный инцидент;
      - `assignToHall(const ExhibitionHall&)` (требует активной смены), `inspectDisplayCase(DisplayCase&)`, `respondToIncident()`.
    - **Наследование:** `Employee`. **Ассоциации:** `ExhibitionHall`, `DisplayCase`.

38. **`HRDepartment`**
    - **Назначение:** Отдел кадров, хранящий полиморфный реестр `std::vector<std::shared_ptr<Employee>>` без object slicing.
    - **Поля (3):** `departmentHead_`, `maxStaffQuota_`, `staffRoster_`.
    - **Методы (4):** `hireEmployee(const Employee&)` (вызывает `employee.clone()`, проверяет уникальность ID и квоту), `dismissEmployee(const string&)`, `countStaffOnDuty()`, `calculateTotalPayroll()` (полиморфный расчёт ФОТ).
    - **Ассоциации:** `Employee`.

---

### Модуль 7. Реставрационная мастерская (`include/RestorationLab.h`, `src/RestorationLab.cpp`)

39. **`RestorationMaterial`**
    - **Назначение:** Учёт реставрационных реагентов и расходников в граммах.
    - **Поля (4):** `materialName_`, `quantityGrams_`, `costPerGram_`, `isToxic_`.
    - **Методы (3):** `consumeMaterial(double)`, `restockMaterial(double)`, `calculateStockValue()`.

40. **`ConditionReport`**
    - **Назначение:** Официальный акт дефектовки технического состояния экспоната.
    - **Поля (5):** `reportId_`, `artifactId_`, `inspectorName_`, `recordedCondition_`, `hasStructuralCracks_`.
    - **Методы (3):**
      - `assessUrgencyLevel()` — оценивает срочность реставрации по полной 5-уровневой шкале `1–5` (`5`: структурные трещины или `< 25%`; `4`: `< 45%`; `3`: `< 65%`; `2`: `< 85%`; `1`: `>= 85%`);
      - `recommendConservationHours()` — рассчитывает плановые часы `(100 - condition) * 0.8 + (20 ч при трещинах)`;
      - `isFitForTransport()` — допускает к перевозке при отсутствии трещин и сохранности `>= 65%`.

41. **`RestorationTask`**
    - **Назначение:** Наряд-задание на консервацию и реставрацию (статус завершения `isCompleted()` реализован как inline-геттер).
    - **Поля (6):** `taskId_`, `artifactId_`, `assignedRestorerId_`, `targetCondition_`, `estimatedCost_`, `isFinished_`.
    - **Методы (3):**
      - `executeTask(Artifact&, Restorer&, RestorationMaterial&, double gramsNeeded)` — атомарно проверяет статус наряда, ID предмета, назначенного мастера, смену и квалификацию **до** списания материала, затем расходует реагент и восстанавливает экспонат до `targetCondition_`;
      - `calculateActualCost(const RestorationMaterial&, double gramsUsed, double laborHours)` — считает себестоимость (`gramsUsed * costPerGram + laborHours * 45.0`);
      - `estimateRemainingWorkHours(const Artifact&)` — оценивает оставшиеся трудозатраты (`0.8 ч` на 1% дефицита до `targetCondition_`, с коэффициентом `1.25` для аварийных предметов `< 40%`; `0.0` для завершённых).
    - **Ассоциации:** `Artifact`, `Restorer`, `RestorationMaterial`.

42. **`RestorationWorkshop`**
    - **Назначение:** Центральная реставрационная лаборатория с очередью нарядов и квотой одновременных задач.
    - **Поля (4):** `workshopName_`, `maxConcurrentTasks_`, `equipmentBudget_`, `activeTasks_`.
    - **Методы (3):** `acceptForRestoration(const Artifact&, const Restorer&)` (защита от дубликата активного наряда, квота, квалификация), `completeTaskById(...)`, `countPendingTasks()`.
    - **Ассоциации:** `RestorationTask`, `Artifact`, `Restorer`, `RestorationMaterial`.

---

### Модуль 8. Система безопасности (`include/SecuritySystem.h`, `src/SecuritySystem.cpp`)

43. **`SecurityCamera`**
    - **Назначение:** Камера охранного видеонаблюдения с ночным режимом и локальным архивом (`2.5 ГБ/ч`, лимит `100 ГБ`).
    - **Поля (5):** `cameraId_`, `hallNumber_`, `isRecording_`, `hasNightVision_`, `storageUsedGb_`.
    - **Методы (4):** `startRecording()`, `stopRecording()`, `recordFootage(double hours)`, `archiveAndClearStorage()`.

44. **`AlarmTrigger`**
    - **Назначение:** Адресный датчик охранно-пожарной сигнализации музейной зоны.
    - **Поля (4):** `triggerId_`, `zoneHallNumber_`, `isArmed_`, `isTripped_`.
    - **Методы (4):** `armTrigger()`, `disarmTrigger(SecurityGuard&)` (снятие с охраны дежурным охранником), `tripAlarm()`, `resetAlarm(SecurityGuard&)`.
    - **Ассоциации:** `SecurityGuard`.

45. **`AccessBadge`**
    - **Назначение:** Электронный смарт-пропуск сотрудника (уровни допуска 1–5).
    - **Поля (4):** `badgeCode_`, `employeeId_`, `clearanceLevel_`, `isRevoked_`.
    - **Методы (3):** `canAccessVault(const StorageVault&)`, `upgradeClearance(int)`, `revokeBadge()`.
    - **Ассоциации:** `StorageVault`.

46. **`SecurityControlCenter`**
    - **Назначение:** Главный диспетчерский пункт охраны комплекса.
    - **Поля (4):** `centerId_`, `isLockdownActive_`, `cameras_`, `alarms_`.
    - **Методы (4):** `registerCamera(const SecurityCamera&)` (проверка уникальности ID), `registerAlarm(const AlarmTrigger&)` (проверка уникальности ID), `triggerEmergencyLockdown(ExhibitionHall&)`, `liftLockdown(SecurityGuard&)`.
    - **Ассоциации:** `SecurityCamera`, `AlarmTrigger`, `ExhibitionHall`, `SecurityGuard`.

---

### Модуль 9. Финансы, касса и сувенирный магазин (`include/FinanceAndShop.h`, `src/FinanceAndShop.cpp`)

47. **`MuseumBudget`**
    - **Назначение:** Расчётный счёт и финансовый бюджет музея с защитой от повторного начисления субсидии.
    - **Поля (6):** `fiscalYear_`, `currentBalance_`, `totalRevenue_`, `totalExpenses_`, `stateSubsidy_`, `subsidyApplied_`.
    - **Методы (4):** `receiveIncome(double)`, `allocateExpense(double)`, `applyStateSubsidy()` (однократное зачисление; повторный вызов бросает `InvalidArtifactDataException`), `calculateNetBalance()`.

48. **`TicketOffice`**
    - **Назначение:** Центральная билетная касса с честным раздельным учётом наличных и безналичных платежей и атомарными операциями.
    - **Поля (4):** `officeId_`, `cashInRegister_`, `soldTicketsCount_`, `discountPolicy_`.
    - **Методы (3):**
      - `sellTicket(Visitor&, const Exhibition&, ExhibitionHall&, MuseumBudget&, bool payByCard = false)` — атомарно проверяет статус выставки, вместимость зала и баланс посетителя до изменения состояния; при `payByCard == false` выручка поступает **только** в кассу `cashInRegister_` (без двойного учёта в `MuseumBudget` до инкассации), при `payByCard == true` — сразу в `MuseumBudget`;
      - `processTicketRefund(Ticket&, Visitor&, MuseumBudget&)` — атомарно проверяет валидность билета и владельца, затем возвращает средства из `cashInRegister_`, а недостающий остаток покрывает из `MuseumBudget`;
      - `transferCashToBudget(MuseumBudget&)` — инкассирует накопленную наличность из кассы в бюджет.
    - **Ассоциации:** `DiscountPolicy`, `Visitor`, `Exhibition`, `ExhibitionHall`, `Ticket`, `MuseumBudget`.

49. **`DonationGrant`**
    - **Назначение:** Меценатский взнос или целевой научный грант с защитой от двойного зачисления.
    - **Поля (5):** `grantId_`, `sponsorName_`, `amount_`, `targetPurpose_`, `isTransferred_`.
    - **Методы (3):** `transferToBudget(MuseumBudget&)`, `canFundRestoration(const RestorationTask&)`, `isLargePatron()` (`>= 10 000`).
    - **Ассоциации:** `MuseumBudget`, `RestorationTask`.

50. **`SouvenirItem`**
    - **Назначение:** Товарная позиция сувенирной лавки.
    - **Поля (5):** `skuCode_`, `itemName_`, `unitPrice_`, `stockQuantity_`, `relatedExhibitionId_`.
    - **Методы (3):** `sellUnits(int)`, `restockUnits(int)`, `applyMemberDiscountPrice(const MembershipCard&)` (`Platinum -20%`, `Gold -15%`, `Silver -10%` для активных карт).
    - **Ассоциации:** `MembershipCard`.

51. **`GiftShop`**
    - **Назначение:** Арт-магазин при музее с поддержкой скидок по клубным картам и атомарных продаж.
    - **Поля (4):** `shopName_`, `dailySales_`, `transactionsCount_`, `inventory_`.
    - **Методы (3):**
      - `addSouvenirItem(const SouvenirItem&)` — добавляет позицию с проверкой уникальности SKU;
      - `purchaseSouvenir(Visitor&, const string& skuCode, int quantity, MuseumBudget&, const MembershipCard* memberCard = nullptr)` — атомарно проверяет наличие и баланс, применяет опциональную скидку по `MembershipCard`, списывает оплату/товар и зачисляет выручку в бюджет;
      - `calculateInventoryValue()` — рассчитывает суммарную стоимость товарных остатков.
    - **Ассоциации:** `SouvenirItem`, `Visitor`, `MuseumBudget`, `MembershipCard`.

52. **`Museum` (Главный фасад системы)**
    - **Назначение:** Центральный агрегирующий класс всего музейного комплекса.
    - **Поля (9):** `museumName_`, `foundedYear_`, `city_`, `catalog_`, `vault_`, `budget_`, `hrDepartment_`, `securityCenter_`, `halls_`.
    - **Методы (5):**
      - `addExhibitionHall(const ExhibitionHall&)` — добавляет выставочный зал с проверкой уникальности номера;
      - `acquireNewArtifact(Artifact&, int targetHallNumber, const string& description)` — проверяет наличие целевого зала, оприходует предмет в `StorageVault` и регистрирует в `CollectionCatalog` с автоматическим откатом `vault_` и флага `isOnDisplay` при ошибке регистрации;
      - `payMonthlyStaffSalaries()` — полиморфно рассчитывает ФОТ через `HRDepartment` и списывает его из `MuseumBudget`;
      - `calculateTotalVisitorCapacity()` — суммирует предельную вместимость всех залов;
      - `generateAnnualSummaryReport()` — формирует итоговую текстовую сводку о состоянии музея.
    - **Ассоциации:** `CollectionCatalog`, `StorageVault`, `MuseumBudget`, `HRDepartment`, `SecurityControlCenter`, `ExhibitionHall`, `Artifact`.

---

### Модуль 10. Иерархия исключений (`include/MuseumExceptions.h`, `src/MuseumExceptions.cpp`)

Все 13 классов ошибок наследуются от `std::runtime_error`, имеют уникальный числовой код `#1000–#1012` и строковую категорию. В совокупности модуль содержит **9 `private`-полей**, **1 содержательный бизнес-метод** (`MuseumException::formatErrorReport()`) и **9 геттеров**:

1. **`MuseumException`** (код `#1000`, `MUSEUM_ERROR`) — базовый класс; поля `category_`, `errorCode_`; геттеры `category()`, `errorCode()`; метод `formatErrorReport()` формирует строку `"[CATEGORY #CODE] message"`.
2. **`ArtifactNotFoundException`** (код `#1001`, `ARTIFACT_NOT_FOUND`) — поле `inventoryNumber_`, геттер `inventoryNumber()`.
   - *Места выброса:* `StorageVault::withdrawArtifact`, `StorageRack::removeFromShelf`, `CollectionCatalog::findEntryByArtifactId`, `ExhibitionSchedule::openScheduledExhibition`, `RestorationWorkshop::completeTaskById`, `GiftShop::purchaseSouvenir`.
3. **`InvalidArtifactDataException`** (код `#1002`, `INVALID_ARTIFACT`) — нарушение числовых/логических инвариантов, пустые идентификаторы и попытки дублирования.
   - *Места выброса:* валидация конструкторов (`Dimensions`, `HistoricalEra`, `ArtistProfile`, `Artifact`, `Painting`, `AncientManuscript`, `ArcheologicalFind`, `ClimateSensor`, `ClimateControlUnit`, `DisplayCase`, `LightingSystem`, `ExhibitionHall`, `StorageVault`, `StorageRack`, `TransportCrate`, `PartnerMuseum`, `LoanAgreement`, `CatalogEntry`, `CollectionCatalog`, `Exhibition`, `ExcursionRoute`, `GuidedTour`, `AudioGuideDevice`, `SpecialEvent`, `ExhibitionSchedule`, `DiscountPolicy`, `Visitor`, `Ticket`, `CloakroomTag`, `SecurityCamera`, `AlarmTrigger`), валидация параметров и защита от дубликатов/повторов (`Artifact::degradeCondition`/`repairCondition`/`calculateInsurancePremium`, `ClimateSensor::updateReadings`/`isWithinNorms`, `DisplayCase::mountArtifact`, `StorageVault::depositArtifact`, `StorageRack::placeOnShelf`, `TransportCrate::packArtifact`, `CatalogEntry::relocateToHall`, `CollectionCatalog::registerArtifact`, `Exhibition::addExhibit`, `AudioGuideDevice::playTrack`, `ExhibitionSchedule::scheduleExhibition`/`scheduleEvent`, `DiscountPolicy::calculateDiscountPercent`, `Visitor::payAmount`, `SecurityGuard::assignToHall`, `HRDepartment::hireEmployee`, `RestorationTask::executeTask`/`estimateRemainingWorkHours`, `RestorationWorkshop::acceptForRestoration`, `SecurityControlCenter::registerCamera`/`registerAlarm`, `MuseumBudget::applyStateSubsidy`, `GiftShop::addSouvenirItem`/`purchaseSouvenir`, `Museum::addExhibitionHall`/`acquireNewArtifact`).
4. **`HallOvercapacityException`** (код `#1003`, `OVERCAPACITY`) — поле `maxCapacity_`, геттер `maxCapacity()`.
   - *Места выброса:* `DisplayCase::mountArtifact`, `ExhibitionHall::admitVisitors`, `StorageVault::depositArtifact`, `StorageRack::placeOnShelf`, `TransportCrate::packArtifact`, `Exhibition::addExhibit`, `CloakroomTag::acceptItems`, `HRDepartment::hireEmployee`, `RestorationWorkshop::acceptForRestoration`, `SecurityCamera::recordFootage`, `TicketOffice::sellTicket`.
5. **`ClimateOutOfRangeException`** (код `#1004`, `CLIMATE_ALERT`) — поля `actualValue_`, `allowedLimit_`, геттеры `actualValue()`, `allowedLimit()`.
   - *Места выброса:* `ClimateControlUnit::verifyArtifactSafety` (влажность вне `[30%, maxHumidityPercent_]`), `ClimateControlUnit::verifyPaintingLight` (освещённость выше допустимого порога картины).
6. **`TicketSoldOutException`** (код `#1005`, `TICKET_SOLD_OUT`) — отсутствие свободных мест или складского остатка.
   - *Места выброса:* `GuidedTour::enrollParticipant`, `SpecialEvent::registerGuest`, `SouvenirItem::sellUnits`, `GiftShop::purchaseSouvenir`.
7. **`InvalidTicketException`** (код `#1006`, `INVALID_TICKET`) — недействительный билет, карта лояльности, статус аренды или повторный перевод гранта.
   - *Места выброса:* `Ticket::validateAndUse`, `Ticket::refundTicket`, `TicketOffice::processTicketRefund`, `MembershipCard::redeemPoints`, `AudioGuideDevice::playTrack`, `DonationGrant::transferToBudget`.
8. **`InsufficientFundsException`** (код `#1007`, `INSUFFICIENT_FUNDS`) — поля `requiredAmount_`, `availableBalance_`, геттеры `requiredAmount()`, `availableBalance()`.
   - *Места выброса:* `Visitor::payAmount`, `RestorationMaterial::consumeMaterial`, `MuseumBudget::allocateExpense` (в том числе через `Museum::payMonthlyStaffSalaries` и `TicketOffice::processTicketRefund`), `TicketOffice::sellTicket`, `GiftShop::purchaseSouvenir`.
9. **`RestorationRequiredException`** (код `#1008`, `RESTORATION_REQUIRED`) — поле `currentCondition_`, геттер `currentCondition()`.
   - *Места выброса:* `DisplayCase::mountArtifact`, `TransportCrate::packArtifact`, `LoanAgreement::validateLoanForArtifact`, `Exhibition::addExhibit`.
10. **`SecurityBreachException`** (код `#1009`, `SECURITY_BREACH`) — нарушение охранного режима и прав доступа.
    - *Места выброса:* `DisplayCase::mountArtifact`, `DisplayCase::unmountArtifact` (запертая витрина), `CloakroomTag::releaseItems` (свободный номерок или чужой владелец), `AlarmTrigger::tripAlarm` (снятая с охраны зона), `AccessBadge::upgradeClearance` (отозванный пропуск).
11. **`StaffNotAvailableException`** (код `#1010`, `STAFF_UNAVAILABLE`) — отсутствие сотрудника на смене, нехватка квалификации/ресурса или неизвестный сотрудник.
    - *Места выброса:* `Curator::organizeExhibition`, `TourGuide::leadGuidedTour`, `Restorer::performRestoration`, `SecurityGuard::assignToHall`/`inspectDisplayCase`/`respondToIncident`, `HRDepartment::dismissEmployee`, `AudioGuideDevice::rentToVisitor`/`playTrack`, `RestorationTask::executeTask`, `RestorationWorkshop::acceptForRestoration`, `AlarmTrigger::disarmTrigger`/`resetAlarm`, `SecurityControlCenter::liftLockdown`.
12. **`ExhibitionClosedException`** (код `#1011`, `EXHIBITION_CLOSED`) — операции над закрытой/пустой выставкой или завершённой/неподготовленной экскурсией.
    - *Места выброса:* `Exhibition::openExhibition` (и через `ExhibitionSchedule::openScheduledExhibition`), `GuidedTour::enrollParticipant`/`cancelParticipant`/`conductTour`, `TicketOffice::sellTicket`.
13. **`LoanAgreementViolationException`** (код `#1012`, `LOAN_VIOLATION`) — нарушение условий межмузейного займа.
    - *Места выброса:* `LoanAgreement::validateLoanForArtifact` (несовпадение ID, недопустимый рейтинг/верификация партнёра, залог `< 20%`), `LoanAgreement::completeReturn` (повторное закрытие договора или несовпадение музея-партнёра).

---

## 6. Применение принципов ООП и паттернов проектирования

1. **Инкапсуляция:**
   - Все **267 полей** всех 65 классов (258 в доменных классах и 9 в исключениях) строго закрыты спецификатором `private:`.
   - Изменение состояния происходит исключительно через публичный интерфейс с валидацией бизнес-инвариантов, контролем уникальности идентификаторов и выбросом профильных исключений `MuseumException`.
2. **Наследование:**
   - Иерархия артефактов (4 связи): `Artifact` $\to$ `Painting`, `Sculpture`, `AncientManuscript`, `ArcheologicalFind`.
   - Иерархия сотрудников (4 связи): `Employee` $\to$ `Curator`, `TourGuide`, `Restorer`, `SecurityGuard`.
   - Трёхуровневая иерархия исключений (13 связей): `std::runtime_error` $\to$ `MuseumException` $\to$ 12 прикладных исключений (`#1001–#1012`).
3. **Полиморфизм (без object slicing):**
   - Виртуальные деструкторы `virtual ~Artifact()` и `virtual ~Employee()` гарантируют безопасное полиморфное удаление (в том числе через `std::unique_ptr<Artifact>` в CLI и `std::shared_ptr<Employee>` в отделе кадров).
   - **Переопределение страховых расчётов (`calculateInsurancePremium`):** реализовано в 3 наследниках `Artifact` (`Painting` учитывает защитное стекло, `AncientManuscript` — статус оцифровки, `ArcheologicalFind` — уровень хрупкости 1–10).
   - **Переопределение расчёта зарплат (`calculateMonthlySalary`):** реализовано во всех 4 наследниках `Employee` (`Curator`, `TourGuide`, `Restorer`, `SecurityGuard`) с учётом профильных надбавок.
   - **Виртуальное клонирование (`clone()`):** `Employee` и все 4 наследника реализуют `virtual std::shared_ptr<Employee> clone() const`; `HRDepartment` хранит штат в `std::vector<std::shared_ptr<Employee>>`, полностью исключая **object slicing** при найме и расчёте ФОТ (`calculateTotalPayroll()`).
   - Полиморфный перехват и диагностика ошибок через `catch (const MuseumException&)`.
4. **Композиция и агрегация:**
   - **Композиция:** фасад `Museum` владеет по значению `CollectionCatalog`, `StorageVault`, `MuseumBudget`, `HRDepartment`, `SecurityControlCenter` и `std::vector<ExhibitionHall>`; `Artifact` компонует `Dimensions` и `HistoricalEra`.
   - **Агрегация:** `DisplayCase` и `StorageVault` хранят невладеющие указатели `Artifact*` (в `src/main.cpp` вектор `ownedArtifacts` объявлен до `Museum`, гарантируя корректный порядок уничтожения).
5. **Паттерны проектирования, RAII и атомарность:**
   - **Фасад (Facade):** `Museum` координирует работу подсистем.
   - **Стратегия (Strategy):** `DiscountPolicy` инкапсулирует алгоритмы вычисления льготных и групповых скидок.
   - **Прототип (Prototype):** виртуальный `Employee::clone()` для полиморфного копирования сотрудников.
   - **RAII и Rule of 5 в `DisplayCase`:** деструктор `~DisplayCase()` автоматически сбрасывает `isOnDisplay(false)` у выставленного предмета, копирование запрещено (`= delete`), а move-конструктор и move-присваивание (`noexcept`) корректно переносят невладеющий указатель и замок.
   - **Атомарность критических операций:** финансовые транзакции (`TicketOffice::sellTicket`, `processTicketRefund`, `GiftShop::purchaseSouvenir`), реставрация (`RestorationTask::executeTask` не списывает реагент при отказе по смене/квалификации), складской учёт (`StorageRack`) и приёмка экспоната (`Museum::acquireNewArtifact` откатывает `StorageVault` и `isOnDisplay` при сбое регистрации в каталоге).

---

## 7. Сквозной бизнес-сценарий (End-to-End Workflow)

В интерактивном консольном приложении ([src/main.cpp](src/main.cpp)) и интеграционном тесте `MuseumFullWorkflowIntegration` ([tests/test_museum.cpp](tests/test_museum.cpp)) продемонстрирована полная цепочка работы музея:

1. **Инициализация комплекса и приёмка коллекции:**
   Создаётся `Museum` («Национальный художественно-исторический музей», осн. 1939, Минск) с двумя залами и штатом из 4 сотрудников разных ролей (`Curator`, `TourGuide`, `Restorer`, `SecurityGuard`) на смене. Через `acquireNewArtifact()` принимаются картина `Painting` «Мадонна с цветком» (`ART-001`, `$250 000`, сохранность `92%`) и археологическая находка `ArcheologicalFind` «Античная амфора» (`ART-002`, `$45 000`, сохранность `32%`, хрупкость `8/10`) — оба предмета оприходуются в `StorageVault` и регистрируются в `CollectionCatalog`.
2. **Экспертиза и реставрация повреждённого экспоната (пункт 6):**
   Античная амфора находится в аварийном состоянии (`32%` сохранности со структурными трещинами). Куратор формирует акт дефектовки `ConditionReport` (срочность **5/5**, плановые трудозатраты `74.4 ч`). Мастерская `RestorationWorkshop` («Лаборатория керамики») оформляет наряд `TASK-ART-002`, списывает `25 г` акрилового консолиданта `RestorationMaterial`, и мастер-реставратор 5-го разряда восстанавливает амфору до `95%`.
3. **Монтаж выставки и охрана витрины (пункт 3):**
   Куратор включает картину «Мадонна с цветком» в выставку «Сокровища мирового искусства» (`EXH-MAIN`). На полотно устанавливается антибликовое стекло (`Painting::installProtectiveGlass()`), картина монтируется в герметичную витрину `DisplayCase` (`CASE-101`), а дежурный охранник `SecurityGuard` осматривает и запирает её (`inspectDisplayCase`).
4. **Контроль микроклимата и видеонаблюдения (пункт 7):**
   `ClimateControlUnit` выравнивает показания датчика `ClimateSensor` до целевых норм (`20 °C`, `45%`, `120 лк`), а камера `SecurityCamera` записывает `4 ч` архива (`10 ГБ`) и регистрируется на пульте `SecurityControlCenter`.
5. **Продажа билета со скидкой и инкассация (пункт 4):**
   Студент-член клуба `Visitor` покупает билет через `TicketOffice::sellTicket(..., payByCard = false)` с применением льготы из `DiscountPolicy` (наличные поступают в `cashInRegister_`), после чего касса переводит выручку на расчётный счёт музея вызовом `transferCashToBudget(museum.budget())` без двойного учёта, а билет гасится `validateAndUse()`.
6. **Экскурсия и аудиогид (пункт 5):**
   Экскурсовод `TourGuide` проводит группу `GuidedTour` по двухзальному маршруту `ExcursionRoute` (`45 мин`), а посетителю выдаётся `AudioGuideDevice` с воспроизведением 20-минутного трека.
7. **Сувенирная лавка по клубной карте и меценатский грант (пункт 8):**
   Посетитель покупает 2 альбома репродукций в `GiftShop::purchaseSouvenir(...)` со скидкой `15%` по клубной карте `MembershipCard` уровня `Gold` (`$42.5`), а «Фонд Культурного Наследия» зачисляет целевой грант `DonationGrant` (`$15 000`) в бюджет музея.
8. **Полиморфная выплата зарплат (пункт 9):**
   `Museum::payMonthlyStaffSalaries()` полиморфно рассчитывает ФОТ всех 4 сотрудников (`Curator`, `TourGuide`, `Restorer`, `SecurityGuard`) через `HRDepartment::calculateTotalPayroll()` (с учётом стажа и ролевых надбавок без object slicing) и списывает итоговую сумму из `MuseumBudget`.

---

## 8. Руководство по консольному интерфейсу (CLI)

Запуск программы без аргументов открывает интерактивное меню оператора музея:

```text
======================================================================
          Лабораторная работа №2: Информационная система «МУЗЕЙ»
======================================================================
Музей: Национальный художественно-исторический музей (Минск, осн. 1939)
Залов: 2 | Экспонатов в каталоге: 2 | В фондохранилище: 2 | Штат: 4 | Баланс бюджета: 150000
Активная выставка: «Сокровища мирового искусства» (ОТКРЫТА, экспонатов: 1)
----------------------------------------------------------------------
  1. Просмотреть каталог экспонатов и залы музея
  2. Приобрести новый экспонат в коллекцию музея
  3. Открыть выставку и разместить экспонат в витрине
  4. Продать билет посетителю через кассу (с учётом льгот)
  5. Провести групповую экскурсию с гидом и выдать аудиогид
  6. Отправить повреждённый экспонат в реставрационную мастерскую
  7. Проверить микроклимат зала и систему безопасности
  8. Продать сувенир в магазине (по клубной карте) и принять грант
  9. Выплатить ежемесячную зарплату сотрудникам музея
  0. Выход
----------------------------------------------------------------------
Выберите действие:
```

**Особенности реализации CLI (`src/main.cpp`):**
- **Автоматическая поддержка UTF-8 в консоли Windows:** при старте выполняются `SetConsoleOutputCP(CP_UTF8)` и `SetConsoleCP(CP_UTF8)`, поэтому кириллический интерфейс корректно отображается без ручной команды `chcp 65001`.
- **Удобный запуск двойным кликом и автоматизация:** перед выходом программа проверяет `_isatty(_fileno(stdin))` — при интерактивном запуске (двойной клик по `MuseumApp.exe` или работа в терминале) отображается приглашение `Нажмите Enter для выхода...`, а при перенаправлении ввода (`pipe`) или немедленном `EOF` приложение завершается мгновенно с кодом `0` без зависания.
- **Устойчивая обработка ввода и ошибок:** некорректные символы безопасно очищаются из потока ввода, а любые бизнес-исключения `MuseumException` перехватываются с выводом форматированного отчёта `formatErrorReport()`.

---

## 9. Модульное тестирование (`UnitTest++`)

Тестовый набор [tests/test_museum.cpp](tests/test_museum.cpp) (`SUITE(MuseumDomainTests)`) содержит **50 комплексных тестов** и **975 проверок `CHECK*`** (`CHECK`: 220, `CHECK_EQUAL`: 309, `CHECK_CLOSE`: 216, `CHECK_THROW`: 230), проходящих на **100% (50/50 pass)**.

### 9.1. Реальное бинарное покрытие кода (Visual Studio `Microsoft.CodeCoverage.Console`)

| Файл / группа | Покрыто строк | Всего строк | Покрытие | Примечание |
|---|---|---|---|---|
| `src/Artifacts.cpp` | 178 | 178 | **100.00%** | Все ветки и полиморфные переопределения |
| `src/HallsAndClimate.cpp` | 215 | 215 | **100.00%** | Вкл. RAII/move `DisplayCase` и offline датчика |
| `src/StorageAndLogistics.cpp` | 172 | 172 | **100.00%** | Стеллажи, кофры, займы, каталог |
| `src/ExhibitionsAndEvents.cpp` | 170 | 170 | **100.00%** | Выставки, туры, аудиогиды, расписание |
| `src/VisitorsAndTickets.cpp` | 155 | 155 | **100.00%** | Скидки, билеты, карты, гардероб, отзывы |
| `src/StaffAndHR.cpp` | 176 | 177 | **99.44%** | 1 недостижимая защитная ветка `hall.hallNumber() <= 0` |
| `src/RestorationLab.cpp` | 109 | 109 | **100.00%** | 5 уровней срочности, атомарность нарядов |
| `src/SecuritySystem.cpp` | 89 | 89 | **100.00%** | Камеры, сигнализация, пропуски, Lockdown |
| `src/FinanceAndShop.cpp` | 192 | 193 | **99.48%** | 1 строка — закрывающая `}` после `throw;` в откате |
| `src/MuseumExceptions.cpp` | 54 | 54 | **100.00%** | Все 13 исключений и их геттеры |
| **Итого `src/*.cpp` (без `main.cpp`)** | **1510** | **1512** | **99.87%** | **8 из 10 модулей на 100.00%** |
| **Итого `include/*.h` (9 заголовков)** | **241** | **241** | **100.00%** | Все inline-геттеры и сеттеры |
| **ВСЕГО (`museum_lib`)** | **1751** | **1753** | **99.89%** | **100% всех достижимых строк** |

### 9.2. Перечень всех 50 модульных и интеграционных тестов

1. `BaseMuseumExceptionProperties` — проверка базового `MuseumException`, кодов ошибок и форматирования;
2. `ArtifactAndCapacityExceptionsProperties` — исключения поиска, валидации и переполнения;
3. `ClimateFundsAndRestorationExceptionsProperties` — исключения климата, финансов и аварийного состояния;
4. `RemainingExceptionsProperties` — исключения билетов, пропусков, закрытых выставок и нарушений займов;
5. `DimensionsCalculationsAndValidation` — объём, площадь основания, проверка вхождения габаритов и валидация;
6. `HistoricalEraBehavior` — хронология эпох, проверка древности (`<= 500`), валидация границ;
7. `ArtistProfileBehavior` — годы жизни, активность автора, соответствие эпохе;
8. `ArtifactBaseBehaviorAndValidation` — износ, реставрация, базовый расчёт страховки с коэффициентом древности;
9. `PaintingLightAndArtisticValue` — допустимый световой поток, защитное стекло, художественная оценка;
10. `SculptureFloorLoadAndWax` — статическая нагрузка на перекрытие, прочность пола, идемпотентное воскование (`isWaxed_`);
11. `AncientManuscriptDigitizationAndHumidity` — оцифровка, допустимый диапазон влажности, оценка времени чтения;
12. `ArcheologicalFindAuthenticityAndTransportRisk` — радиоуглеродная проверка, индекс риска перевозки, срок хранения;
13. `ClimateSensorAndControlUnitBehavior` — калибровка датчиков, автоподстройка климата, валидация рукописей и картин;
14. `DisplayCaseAndLightingSystemBehavior` — монтаж/демонтаж с `unlockCase()`, запрет доступа к запертой витрине, ночной режим освещения;
15. `ExhibitionHallAndStorageVaultBehavior` — приём посетителей, размещение скульптур, депозитарий экспонатов;
16. `StorageRackAndTransportCrateBehavior` — грузоподъёмность стеллажей, климатические кофры и расчёт брутто;
17. `PartnerMuseumAndLoanAgreementBehavior` — рейтинг надёжности музеев, залоговые депозиты, штрафы за повреждение;
18. `CatalogEntryAndCollectionCatalogBehavior` — онлайн-публикация, перемещение по залам, подстрочный поиск;
19. `ExhibitionAndExcursionRouteBehavior` — открытие/закрытие выставок, временные и VIP-тарифы, маршруты по залам;
20. `GuidedTourAudioGuideSpecialEventAndSchedule` — лимиты групп, аренда аудиогидов, спецмероприятия, расписание;
21. `DiscountPolicyVisitorAndTicketBehavior` — льготные проценты, оплата из кошелька, валидация и возврат билетов;
22. `MembershipCloakroomAndFeedbackEdgeCases` — апгрейд карты лояльности до `Platinum`, гардероб, книга отзывов;
23. `StaffClassesAndHRDepartmentEdgeCases` — смены персонала, `assignToHall` на смене и вне смены, рейтинг гидов, сертификация, квота кадров;
24. `RestorationLabClassesEdgeCases` — списание реагентов, все 5 уровней `ConditionReport::assessUrgencyLevel()`, наряды мастерской;
25. `SecuritySystemClassesEdgeCases` — видеоархив в ГБ, тревожные извещатели, отзыв электронных пропусков;
26. `FinanceAndGiftShopEdgeCases` — бюджет, субсидия, покупка сувениров с клубной скидкой, спонсорские гранты;
27. `MuseumFullWorkflowIntegration` — полный интеграционный сценарий работы музейного комплекса;
28. `CuratorAndGuideQualificationChecks` — проверка специализации куратора и рабочих языков экскурсовода;
29. `RestorerMasterpieceQualificationCheck` — запрет допуска младших реставраторов к шедеврам (`>= 100 000`);
30. `SecurityGuardDutyAndIncidentResponse` — инспекция витрин и реагирование на инциденты с рацией;
31. `RestorationWorkshopQueueLimit` — квота очереди мастерской и обработка неизвестных нарядов;
32. `SecurityLockdownAndEmergencyEvacuation` — режим экстренной блокировки (`Lockdown`) и эвакуация залов;
33. `AllThirteenExceptionsReportsAndPolymorphicCatch` — проверка всех 13 исключений, `formatErrorReport()`, полиморфного `catch (const MuseumException&)` и геттеров на реально выброшенных бизнес-методами ошибках;
34. `ArtifactsValidationAndEdgeBranches` — все валидации конструкторов и граничные ветки 8 классов модуля `Artifacts`;
35. `ArtifactsPolymorphicInsurancePremium` — полиморфный вызов `calculateInsurancePremium` через `const Artifact*`/`&` для `Artifact`, `Painting`, `AncientManuscript` и `ArcheologicalFind`;
36. `ClimateSensorDisconnectAndExactClimateLimits` — `disconnectSensor()`, неактивный датчик в `isWithinNorms()` и точные `allowedLimit()` в `ClimateControlUnit`;
37. `DisplayCaseRaiiMoveAndLockSemantics` — RAII-деструктор `~DisplayCase()`, move-конструктор/присваивание, блокировка и переполнение витрины;
38. `LightingSystemExhibitionHallAndStorageVaultDeep` — ветки расчёта `maxLux_`, нулевая вместимость зала, дубликаты и извлечение из `StorageVault`;
39. `StorageRackAndTransportCrateDeep` — дубликаты на стеллаже, снятие с обнулением нагрузки, не-ударопрочный и занятый кофр;
40. `PartnerMuseumAndLoanAgreementDeep` — границы рейтинга партнёра, все ветки `validateLoanForArtifact` и `completeReturn`, синхронизация `partner_`;
41. `CatalogEntryAndCollectionCatalogDeep` — валидации, пустой поисковый запрос, публикация по флагу и защита от дубликатов;
42. `ExhibitionsRoutesToursAudioGuidesEventsScheduleDeep` — граничные ветки всех 6 классов модуля `ExhibitionsAndEvents`, включая `openScheduledExhibition`;
43. `DiscountPolicyVisitorTicketDeep` — все категории льгот, потолок `70%`, все ветки `isEligibleForConcession()`, чужой возврат и повторное использование билета;
44. `MembershipCardCloakroomAndFeedbackDeep` — отсутствие даунгрейда карты после `redeemPoints()`, ошибки гардероба и сводки отзывов 1/3/5 звёзд;
45. `StaffPolymorphicPayrollAndNoSlicing` — полиморфный расчёт ФОТ без object slicing, потолок стажа `+60%`, все степени `Curator` и уникальные выставки;
46. `RestorationLabAtomicityAndDeepBranches` — атомарность `executeTask` (реагент не списывается при ошибке квалификации), `estimateRemainingWorkHours()` и повторный приём;
47. `SecuritySystemDeepBranches` — `stopRecording()`, `disarmTrigger()`, срабатывание в снятой зоне, все исходы `AccessBadge` и дубликаты в пульте;
48. `MuseumBudgetAndTicketOfficeAccountingAtomicity` — отсутствие двойного учёта наличных/карты, атомарность продаж и смешанный возврат (касса + бюджет);
49. `DonationGrantSouvenirAndGiftShopDeep` — порог крупного мецената, скидки активной/неактивной карты, атомарность продаж и дубликаты SKU;
50. `MuseumFacadeEdgeCasesRollbackAndConstGetters` — дубликаты залов, откат `StorageVault` и `isOnDisplay` при дубликате в каталоге, нехватка ФОТ и все `const`-геттеры фасада.

---

## 10. Сборка и запуск проекта

Проект является кроссплатформенным и собирается при помощи стандартного CMake и компилятора с поддержкой C++17 (MSVC 2019/2022/2026, GCC 9+, Clang 10+).

### Готовый standalone-файл для Windows (`MuseumApp.exe`)

В корневой папке `Lab2` находится готовый исполняемый файл **`MuseumApp.exe`** (Release x64), собранный со статической линковкой C++ Runtime (`/MT`, политика `CMP0091 NEW` в `CMakeLists.txt`). Он **не требует установки Visual C++ Redistributable**, автоматически включает UTF-8 в консоли Windows и удерживает окно открытым до нажатия `Enter` при запуске **двойным кликом** в Проводнике (или из терминала: `.\MuseumApp.exe`).

### Сборка и запуск через CMake (Windows / Linux / macOS)

```powershell
# 1. Перейдите в корневую директорию проекта
cd Lab2

# 2. Генерация файлов сборки CMake
cmake -S . -B build

# 3. Компиляция проекта (Release-конфигурация)
cmake --build build --config Release
```

#### Запуск модульных тестов (`UnitTest++` и `CTest`):

```powershell
# Универсальный запуск через CTest:
ctest --test-dir build -C Release --output-on-failure

# Прямой запуск тестового бинарника на Windows (PowerShell / CMD):
.\build\Release\museum_tests.exe

# Прямой запуск на Linux / macOS:
./build/museum_tests
```

#### Запуск консольного приложения Музея:

```powershell
# Windows (готовый файл в корне или свежая сборка CMake):
.\MuseumApp.exe
.\build\Release\museum_app.exe

# Linux / macOS:
./build/museum_app
```

> **Примечание для Windows:** если утилита `cmake` / `ctest` не добавлена в системный `PATH`, команды можно запускать из **Developer PowerShell for VS** или указывать прямой путь к `cmake.exe` / `ctest.exe` из состава Visual Studio.

### Сборка на Linux / macOS через Makefile

```bash
# Переход в папку проекта
cd Lab2

# Сборка приложения и запуск всех 50 тестов
make all

# Только запуск тестов
make test

# Запуск тестов с замером покрытия кода (gcov)
make coverage

# Генерация HTML-документации Doxygen
make docs

# Очистка артефактов сборки
make clean

# Запуск консольного приложения
./build/museum_app
```

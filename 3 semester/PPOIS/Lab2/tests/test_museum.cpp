/**
 * @file test_museum.cpp
 * @author Roman Pushakov (Лабораторная работа №2, ППОИС)
 * @brief Модульные тесты (UnitTest++) для всех 52 доменных классов и 13 классов исключений Музея.
 * @details Содержит 50 тестовых сценариев с покрытием кода > 95%.
 */

#include "Artifacts.h"
#include "ExhibitionsAndEvents.h"
#include "FinanceAndShop.h"
#include "HallsAndClimate.h"
#include "MuseumExceptions.h"
#include "RestorationLab.h"
#include "SecuritySystem.h"
#include "StaffAndHR.h"
#include "StorageAndLogistics.h"
#include "VisitorsAndTickets.h"
#include <UnitTest++/UnitTest++.h>

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

SUITE(MuseumDomainTests) {

    // 1. Базовое исключение MuseumException
    TEST(BaseMuseumExceptionProperties) {
        MuseumException baseEx("General failure", "GENERAL", 1000);
        CHECK_EQUAL("GENERAL", baseEx.category());
        CHECK_EQUAL(1000, baseEx.errorCode());
        CHECK_EQUAL("General failure", baseEx.what());
        CHECK_EQUAL("[GENERAL #1000] General failure", baseEx.formatErrorReport());

        MuseumException defaultEx("Default message");
        CHECK_EQUAL("MUSEUM_ERROR", defaultEx.category());
        CHECK_EQUAL(1000, defaultEx.errorCode());
        CHECK_EQUAL("[MUSEUM_ERROR #1000] Default message", defaultEx.formatErrorReport());
    }

    // 2. Исключения экспонатов и вместимости
    TEST(ArtifactAndCapacityExceptionsProperties) {
        ArtifactNotFoundException notFound("ART-404");
        CHECK_EQUAL("ART-404", notFound.inventoryNumber());
        CHECK_EQUAL("ARTIFACT_NOT_FOUND", notFound.category());
        CHECK_EQUAL(1001, notFound.errorCode());
        CHECK_EQUAL("[ARTIFACT_NOT_FOUND #1001] Artifact not found: ART-404", notFound.formatErrorReport());

        InvalidArtifactDataException badData("Negative weight");
        CHECK_EQUAL("INVALID_ARTIFACT", badData.category());
        CHECK_EQUAL(1002, badData.errorCode());
        CHECK_EQUAL("[INVALID_ARTIFACT #1002] Invalid artifact data: Negative weight", badData.formatErrorReport());

        HallOvercapacityException overcap("Hall 1", 50);
        CHECK_EQUAL(50, overcap.maxCapacity());
        CHECK_EQUAL("OVERCAPACITY", overcap.category());
        CHECK_EQUAL(1003, overcap.errorCode());
        CHECK_EQUAL("[OVERCAPACITY #1003] Capacity exceeded in Hall 1 (max: 50)", overcap.formatErrorReport());
    }

    // 3. Исключения климата, финансов и реставрации
    TEST(ClimateFundsAndRestorationExceptionsProperties) {
        ClimateOutOfRangeException climateEx("Humidity", 72.0, 55.0);
        CHECK_CLOSE(72.0, climateEx.actualValue(), 0.01);
        CHECK_CLOSE(55.0, climateEx.allowedLimit(), 0.01);
        CHECK_EQUAL("CLIMATE_ALERT", climateEx.category());
        CHECK_EQUAL(1004, climateEx.errorCode());
        CHECK_EQUAL("[CLIMATE_ALERT #1004] Climate violation for Humidity", climateEx.formatErrorReport());

        InsufficientFundsException fundsEx(150.0, 40.0);
        CHECK_CLOSE(150.0, fundsEx.requiredAmount(), 0.01);
        CHECK_CLOSE(40.0, fundsEx.availableBalance(), 0.01);
        CHECK_EQUAL("INSUFFICIENT_FUNDS", fundsEx.category());
        CHECK_EQUAL(1007, fundsEx.errorCode());
        const std::string expectedFundsMsg =
            "Insufficient funds: required " + std::to_string(150.0) +
            ", available " + std::to_string(40.0);
        CHECK_EQUAL(expectedFundsMsg, fundsEx.what());
        CHECK_EQUAL("[INSUFFICIENT_FUNDS #1007] " + expectedFundsMsg, fundsEx.formatErrorReport());

        RestorationRequiredException restEx("Broken Vase", 20.0);
        CHECK_CLOSE(20.0, restEx.currentCondition(), 0.01);
        CHECK_EQUAL("RESTORATION_REQUIRED", restEx.category());
        CHECK_EQUAL(1008, restEx.errorCode());
        CHECK_EQUAL("[RESTORATION_REQUIRED #1008] Artifact requires restoration: Broken Vase",
                    restEx.formatErrorReport());
    }

    // 4. Исключения билетов, охраны, персонала, выставок и аренды
    TEST(RemainingExceptionsProperties) {
        TicketSoldOutException soldOut("Night Event");
        InvalidTicketException badTicket("TCK-99");
        SecurityBreachException secBreach("Vault");
        StaffNotAvailableException staffEx("Curator");
        ExhibitionClosedException closedEx("Expo");
        LoanAgreementViolationException loanEx("Low deposit");

        CHECK_EQUAL("TICKET_SOLD_OUT", soldOut.category());
        CHECK_EQUAL(1005, soldOut.errorCode());
        CHECK_EQUAL("Sold out: Night Event", soldOut.what());
        CHECK_EQUAL("[TICKET_SOLD_OUT #1005] Sold out: Night Event", soldOut.formatErrorReport());

        CHECK_EQUAL("INVALID_TICKET", badTicket.category());
        CHECK_EQUAL(1006, badTicket.errorCode());
        CHECK_EQUAL("Invalid or already used ticket: TCK-99", badTicket.what());
        CHECK_EQUAL("[INVALID_TICKET #1006] Invalid or already used ticket: TCK-99", badTicket.formatErrorReport());

        CHECK_EQUAL("SECURITY_BREACH", secBreach.category());
        CHECK_EQUAL(1009, secBreach.errorCode());
        CHECK_EQUAL("Security breach in zone: Vault", secBreach.what());
        CHECK_EQUAL("[SECURITY_BREACH #1009] Security breach in zone: Vault", secBreach.formatErrorReport());

        CHECK_EQUAL("STAFF_UNAVAILABLE", staffEx.category());
        CHECK_EQUAL(1010, staffEx.errorCode());
        CHECK_EQUAL("Staff member not available or unqualified: Curator", staffEx.what());
        CHECK_EQUAL("[STAFF_UNAVAILABLE #1010] Staff member not available or unqualified: Curator",
                    staffEx.formatErrorReport());

        CHECK_EQUAL("EXHIBITION_CLOSED", closedEx.category());
        CHECK_EQUAL(1011, closedEx.errorCode());
        CHECK_EQUAL("Exhibition is currently closed: Expo", closedEx.what());
        CHECK_EQUAL("[EXHIBITION_CLOSED #1011] Exhibition is currently closed: Expo", closedEx.formatErrorReport());

        CHECK_EQUAL("LOAN_VIOLATION", loanEx.category());
        CHECK_EQUAL(1012, loanEx.errorCode());
        CHECK_EQUAL("Loan agreement violation: Low deposit", loanEx.what());
        CHECK_EQUAL("[LOAN_VIOLATION #1012] Loan agreement violation: Low deposit", loanEx.formatErrorReport());
    }

    // 5. Класс Dimensions
    TEST(DimensionsCalculationsAndValidation) {
        Dimensions d(100.0, 200.0, 50.0, 25.0);
        CHECK_CLOSE(100.0, d.widthCm(), 0.01);
        CHECK_CLOSE(200.0, d.heightCm(), 0.01);
        CHECK_CLOSE(50.0, d.depthCm(), 0.01);
        CHECK_CLOSE(25.0, d.weightKg(), 0.01);
        CHECK_CLOSE(1.0, d.calculateVolumeCubicMeters(), 0.001);
        CHECK_CLOSE(0.5, d.calculateFootprintAreaSqMeters(), 0.001);
        CHECK(d.fitsWithin(Dimensions(120.0, 220.0, 60.0, 30.0)));
        CHECK(!d.fitsWithin(Dimensions(80.0, 220.0, 60.0, 30.0)));
        CHECK_THROW(Dimensions(-1.0, 10.0, 10.0, 5.0), InvalidArtifactDataException);
    }

    // 6. Класс HistoricalEra
    TEST(HistoricalEraBehavior) {
        HistoricalEra antiquity("Antiquity", -500, 400, "Greece");
        CHECK_EQUAL("Greece", antiquity.region());
        CHECK(antiquity.containsYear(-100));
        CHECK(!antiquity.containsYear(1500));
        CHECK_EQUAL(900, antiquity.durationYears());
        CHECK(antiquity.isAncient());
        CHECK_THROW(HistoricalEra("", 500, 100, "Rome"), InvalidArtifactDataException);
    }

    // 7. Класс ArtistProfile
    TEST(ArtistProfileBehavior) {
        HistoricalEra antiquity("Antiquity", -500, 400, "Greece");
        HistoricalEra renaissance("Renaissance", 1400, 1600, "Italy");
        ArtistProfile artist("Leonardo", "Italian", 1452, 1519, "High Renaissance");
        CHECK_EQUAL("Italian", artist.nationality());
        CHECK_EQUAL("High Renaissance", artist.artMovement());
        CHECK(artist.wasActiveInYear(1500));
        CHECK(!artist.wasActiveInYear(1455));
        CHECK_EQUAL(67, artist.lifespanYears());
        CHECK(artist.matchesEra(renaissance));
        CHECK(!artist.matchesEra(antiquity));
        CHECK_THROW(ArtistProfile("", "Italian", 1500, 1400, "None"), InvalidArtifactDataException);
    }

    // 8. Базовый класс Artifact
    TEST(ArtifactBaseBehaviorAndValidation) {
        Dimensions dims(50.0, 70.0, 5.0, 4.0);
        HistoricalEra era("Antiquity", -300, 200, "Rome");
        Artifact item("A-10", "Roman Coin", -50, 10000.0, 80.0, dims, era);
        CHECK_EQUAL(-50, item.creationYear());
        CHECK(!item.needsRestoration());
        item.degradeCondition(50.0);
        CHECK(item.needsRestoration());
        item.repairCondition(60.0);
        CHECK_CLOSE(90.0, item.conditionPercent(), 0.01);
        CHECK_CLOSE(675.0, item.calculateInsurancePremium(0.05), 0.01);

        CHECK_THROW(Artifact("", "Title", 100, 10.0, 50.0, dims, era), InvalidArtifactDataException);
        CHECK_THROW(item.degradeCondition(-5.0), InvalidArtifactDataException);
        CHECK_THROW(item.repairCondition(-5.0), InvalidArtifactDataException);
        CHECK_THROW(item.calculateInsurancePremium(-0.1), InvalidArtifactDataException);
    }

    // 9. Класс Painting
    TEST(PaintingLightAndArtisticValue) {
        Dimensions dims(50.0, 70.0, 5.0, 4.0);
        HistoricalEra era("Renaissance", 1400, 1600, "Italy");
        ArtistProfile artist("Raphael", "Italian", 1483, 1520, "Renaissance");
        Painting painting("P-01", "Madonna", 1508, 100000.0, 80.0, dims, era, artist, "Linen", "Oil", 150.0);

        CHECK_EQUAL("Raphael", painting.artist().fullName());
        CHECK(painting.isLightSafe(140.0));
        CHECK(!painting.isLightSafe(170.0));
        painting.installProtectiveGlass();
        CHECK(painting.hasProtectiveGlass());
        CHECK(painting.isLightSafe(170.0));
        CHECK(painting.evaluateArtisticValue() > 90000.0);
    }

    // 10. Класс Sculpture
    TEST(SculptureFloorLoadAndWax) {
        Dimensions heavyDims(100.0, 200.0, 100.0, 400.0);
        HistoricalEra ancientEra("Antiquity", -400, 200, "Rome");
        ArtistProfile sculptor("Phidias", "Greek", -480, -430, "Classical");

        Sculpture statue("S-01", "Apollo", -440, 200000.0, 75.0, heavyDims, ancientEra, sculptor);
        CHECK_EQUAL("Marble", statue.material());
        CHECK(statue.requiresReinforcedFloor());
        CHECK_CLOSE(400.0, statue.calculateFloorLoadKgPerSqM(), 0.1);
        CHECK(statue.verifyFloorCapacity(500.0));
        CHECK(!statue.verifyFloorCapacity(250.0));
        CHECK(!statue.isWaxed());
        statue.applyProtectiveWax();
        CHECK(statue.isOutdoorSafe());
        CHECK(statue.isWaxed());
        CHECK_CLOSE(80.0, statue.conditionPercent(), 0.01);
        // Идемпотентность повторного вощения
        statue.applyProtectiveWax();
        CHECK_CLOSE(80.0, statue.conditionPercent(), 0.01);
    }

    // 11. Класс AncientManuscript
    TEST(AncientManuscriptDigitizationAndHumidity) {
        HistoricalEra ancientEra("Antiquity", -400, 400, "Rome");
        AncientManuscript codex("M-01", "Codex Vaticanus", 350, 80000.0, 70.0,
                                Dimensions(30.0, 40.0, 8.0, 3.0), ancientEra, "Greek", 150, "Ink", 50.0);
        CHECK_EQUAL(150, codex.pageCount());
        CHECK(!codex.isDigitized());
        codex.digitizeManuscript();
        CHECK(codex.isDigitized());
        CHECK_CLOSE(73.0, codex.conditionPercent(), 0.01);
        // Идемпотентность повторной оцифровки
        codex.digitizeManuscript();
        CHECK_CLOSE(73.0, codex.conditionPercent(), 0.01);
        CHECK(codex.isHumiditySafe(45.0));
        CHECK(!codex.isHumiditySafe(65.0));
        CHECK_CLOSE(10.0, codex.estimateReadingHours(), 0.01);
        CHECK_THROW(AncientManuscript("M-02", "Bad", 300, 100.0, 50.0,
                                      Dimensions(10, 10, 10, 1), ancientEra, "Latin", 0),
                    InvalidArtifactDataException);
    }

    // 12. Класс ArcheologicalFind
    TEST(ArcheologicalFindAuthenticityAndTransportRisk) {
        HistoricalEra ancientEra("Antiquity", -400, 400, "Greece");
        ArcheologicalFind amphora("A-01", "Amphora", -300, 30000.0, 60.0,
                                  Dimensions(40.0, 60.0, 40.0, 10.0), ancientEra, "Pompeii", 1976, 4.2, 8);
        CHECK_EQUAL("Pompeii", amphora.excavationSite());
        CHECK_EQUAL(8, amphora.fragilityLevel());
        CHECK(amphora.verifyAuthenticity(-250));
        CHECK(amphora.isAuthenticVerified());
        CHECK(!amphora.verifyAuthenticity(500));
        CHECK(amphora.calculateTransportRisk() > 0.3);
        CHECK_EQUAL(50, amphora.yearsSinceDiscovery(2026));
    }

    // 13. Классы ClimateSensor и ClimateControlUnit
    TEST(ClimateSensorAndControlUnitBehavior) {
        ClimateSensor sensor("SNS-1", 21.0, 48.0, 130.0);
        CHECK_EQUAL("SNS-1", sensor.sensorId());
        CHECK(sensor.isOnline());
        CHECK(sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));
        sensor.updateReadings(28.0, 70.0, 250.0);
        CHECK(!sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));
        sensor.calibrateSensor();
        CHECK(sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));

        ClimateControlUnit unit("CCU-1", 20.0, 45.0, 150.0);
        CHECK(unit.isActive());
        CHECK_CLOSE(20.0, unit.targetTempCelsius(), 0.01);
        CHECK_CLOSE(45.0, unit.targetHumidityPercent(), 0.01);
        unit.adjustToSensor(sensor);
        CHECK_CLOSE(20.0, sensor.temperatureCelsius(), 0.01);

        HistoricalEra era("Medieval", 800, 1400, "Europe");
        AncientManuscript ms("M-10", "Chronicle", 1100, 50000.0, 80.0,
                             Dimensions(20, 30, 5, 2), era, "Slavic", 90, "Ink", 50.0);
        unit.verifyArtifactSafety(ms, sensor);
        sensor.updateReadings(20.0, 75.0, 100.0);
        CHECK_THROW(unit.verifyArtifactSafety(ms, sensor), ClimateOutOfRangeException);

        ArtistProfile painter("Giotto", "Italian", 1267, 1337, "Proto-Renaissance");
        Painting icon("P-10", "Fresco", 1310, 90000.0, 85.0, Dimensions(50, 60, 4, 5), era, painter);
        unit.verifyPaintingLight(icon, sensor);
        sensor.updateReadings(20.0, 45.0, 300.0);
        CHECK_THROW(unit.verifyPaintingLight(icon, sensor), ClimateOutOfRangeException);
    }

    // 14. Классы DisplayCase и LightingSystem
    TEST(DisplayCaseAndLightingSystemBehavior) {
        HistoricalEra era("Medieval", 800, 1400, "Europe");
        Artifact chalice("C-1", "Golden Chalice", 1200, 70000.0, 85.0, Dimensions(20, 30, 20, 3), era);
        DisplayCase showcase("CASE-1", Dimensions(100, 100, 100, 50), true, true);
        CHECK(showcase.isSuitableForFragile());
        showcase.mountArtifact(chalice);
        CHECK_EQUAL(&chalice, showcase.placedArtifact());
        CHECK(chalice.isOnDisplay());
        showcase.lockCase();
        CHECK(showcase.isLocked());
        // Извлечение из запертой витрины запрещено
        CHECK_THROW(showcase.unmountArtifact(), SecurityBreachException);
        CHECK_EQUAL(&chalice, showcase.placedArtifact());
        // После разблокировки извлечение успешно
        showcase.unlockCase();
        CHECK(!showcase.isLocked());
        showcase.unmountArtifact();
        CHECK(showcase.placedArtifact() == nullptr);
        CHECK(!chalice.isOnDisplay());

        Artifact broken("C-2", "Broken", 1200, 1000.0, 20.0, Dimensions(10, 10, 10, 1), era);
        CHECK_THROW(showcase.mountArtifact(broken), RestorationRequiredException);
        Artifact huge("C-3", "Huge", 1200, 1000.0, 90.0, Dimensions(500, 500, 500, 200), era);
        CHECK_THROW(showcase.mountArtifact(huge), InvalidArtifactDataException);

        LightingSystem lights("LGT-1", 10, 200.0, 100);
        lights.activateNightMode();
        CHECK_EQUAL(15, lights.dimmingPercent());
        CHECK_CLOSE(30.0, lights.currentLux(), 0.01);
        CHECK(lights.calculatePowerConsumptionWatts() > 0.0);
    }

    // 15. Классы ExhibitionHall и StorageVault
    TEST(ExhibitionHallAndStorageVaultBehavior) {
        ExhibitionHall hall(1, "Main Hall", 1, 250.0, 40, 500.0);
        hall.admitVisitors(20);
        CHECK_CLOSE(50.0, hall.calculateOccupancyPercent(), 0.01);
        CHECK_THROW(hall.admitVisitors(30), HallOvercapacityException);
        hall.evacuateVisitors();
        CHECK_EQUAL(0, hall.currentVisitors());

        HistoricalEra era("Antiquity", -400, 200, "Rome");
        ArtistProfile sculptor("Master", "Roman", -100, -40, "Roman");
        Sculpture lightStatue("S-1", "Bust", -60, 20000.0, 80.0, Dimensions(50, 60, 50, 50), era, sculptor);
        CHECK(hall.canAccommodateSculpture(lightStatue));

        StorageVault vault("V-1", 1, 3);
        CHECK_EQUAL("V-1", vault.vaultId());
        vault.depositArtifact(lightStatue);
        CHECK(vault.containsArtifact("S-1"));
        CHECK(!vault.containsArtifact("NONE"));
        CHECK_CLOSE(20000.0, vault.calculateTotalStoredValue(), 0.01);
        CHECK_THROW(vault.depositArtifact(lightStatue), HallOvercapacityException);
        Artifact* out = vault.withdrawArtifact("S-1");
        CHECK_EQUAL("S-1", out->inventoryNumber());
        CHECK_THROW(vault.withdrawArtifact("S-1"), ArtifactNotFoundException);
    }

    // 16. Классы StorageRack и TransportCrate
    TEST(StorageRackAndTransportCrateBehavior) {
        Dimensions dims(30, 40, 20, 15.0);
        HistoricalEra era("Modern", 1800, 1950, "Europe");
        Artifact vase("V-100", "Porcelain Vase", 1890, 60000.0, 88.0, dims, era);

        StorageRack rack("R-1", 4, 20.0);
        CHECK_EQUAL("R-1", rack.rackCode());
        rack.placeOnShelf(vase);
        CHECK_CLOSE(15.0, rack.currentWeightKg(), 0.01);
        CHECK_CLOSE(5.0, rack.remainingWeightCapacityKg(), 0.01);
        CHECK_THROW(rack.placeOnShelf(vase), HallOvercapacityException);
        rack.removeFromShelf(vase);
        CHECK_EQUAL(0, rack.storedCount());
        CHECK_THROW(rack.removeFromShelf(vase), ArtifactNotFoundException);

        TransportCrate crate("CR-1", Dimensions(50, 50, 50, 30.0), true, true);
        CHECK_EQUAL("CR-1", crate.crateId());
        crate.packArtifact(vase);
        CHECK_EQUAL("V-100", crate.packedArtifactId());
        CHECK_CLOSE(40.0, crate.calculateGrossWeightKg(vase), 0.01);
        crate.unpackArtifact();
        CHECK(crate.isEmpty());

        Artifact fragile("V-101", "Broken", 1890, 1000.0, 20.0, dims, era);
        CHECK_THROW(crate.packArtifact(fragile), RestorationRequiredException);
        Artifact oversized("V-102", "Oversized", 1890, 1000.0, 90.0, Dimensions(200, 200, 200, 90), era);
        CHECK_THROW(crate.packArtifact(oversized), InvalidArtifactDataException);
    }

    // 17. Классы PartnerMuseum и LoanAgreement
    TEST(PartnerMuseumAndLoanAgreementBehavior) {
        Dimensions dims(30, 40, 20, 15.0);
        HistoricalEra era("Modern", 1800, 1950, "Europe");
        Artifact vase("V-100", "Porcelain Vase", 1890, 60000.0, 88.0, dims, era);

        PartnerMuseum partner("Prado", "Spain", "Madrid", 85.0, true);
        CHECK_EQUAL("Prado", partner.partnerName());
        CHECK(partner.isVerifiedPartner());
        CHECK(partner.isEligibleForHighValueLoan(60000.0));
        CHECK(partner.isEligibleForHighValueLoan(10000.0));

        PartnerMuseum unverified("Small Gallery", "Spain", "Toledo", 90.0, false);
        CHECK(!unverified.isEligibleForHighValueLoan(10000.0));

        LoanAgreement loan("LN-1", "V-100", 30, 15000.0, partner);
        CHECK_EQUAL("LN-1", loan.agreementId());
        CHECK_EQUAL("Prado", loan.partner().partnerName());
        loan.validateLoanForArtifact(vase);
        CHECK(loan.calculateDailyFee() > 0.0);
        loan.completeReturn(partner, true);
        CHECK(loan.isReturned());
        CHECK_CLOSE(70.0, partner.reliabilityRating(), 0.01);
        CHECK_CLOSE(70.0, loan.partner().reliabilityRating(), 0.01);

        LoanAgreement badPartnerLoan("LN-2", "V-100", 30, 20000.0, unverified);
        CHECK_THROW(badPartnerLoan.validateLoanForArtifact(vase), LoanAgreementViolationException);
    }

    // 18. Классы CatalogEntry и CollectionCatalog
    TEST(CatalogEntryAndCollectionCatalogBehavior) {
        Dimensions dims(30, 40, 20, 15.0);
        HistoricalEra era("Modern", 1800, 1950, "Europe");
        Artifact vase("V-100", "Porcelain Vase", 1890, 60000.0, 88.0, dims, era);

        CatalogEntry entry("CAT-1", "V-100", 1, "Imperial vase");
        entry.relocateToHall(3);
        CHECK_EQUAL(3, entry.hallNumber());

        CollectionCatalog catalog("Main Catalog", 2026);
        catalog.registerArtifact(vase, 2, "Imperial porcelain vase");
        CHECK_EQUAL(1, catalog.countPublishedEntries());
        const CatalogEntry& found = catalog.findEntryByArtifactId("V-100");
        CHECK_EQUAL(2, found.hallNumber());
        CHECK_EQUAL(std::size_t{1}, catalog.searchEntries("porcelain").size());
        CHECK_THROW(catalog.findEntryByArtifactId("MISSING"), ArtifactNotFoundException);
    }

    // 19. Классы Exhibition и ExcursionRoute
    TEST(ExhibitionAndExcursionRouteBehavior) {
        ExhibitionHall hall1(1, "Hall 1", 1, 200.0, 30, 500.0);
        Dimensions dims(40, 50, 10, 5.0);
        HistoricalEra era("Classic", 1700, 1850, "France");
        Artifact art("ART-77", "Portrait", 1780, 40000.0, 90.0, dims, era);

        Exhibition exh("EX-1", "French Art", "Painting", 20.0, true);
        CHECK_THROW(exh.openExhibition(), ExhibitionClosedException);
        exh.addExhibit(art, hall1);
        exh.openExhibition();
        CHECK(exh.isOpen());
        CHECK_CLOSE(40.0, exh.calculateExhibitionPrice(true), 0.01);
        exh.closeExhibition();
        CHECK(!exh.isOpen());

        ExcursionRoute route("RT-1", "Classic Tour");
        CHECK_EQUAL("RT-1", route.routeId());
        route.appendHallStop(hall1, 30);
        CHECK(route.includesHall(1));
        CHECK(!route.includesHall(99));
        CHECK_CLOSE(120.0, route.estimateWalkingDistanceMeters(), 0.01);
    }

    // 20. Классы GuidedTour, AudioGuideDevice, SpecialEvent, ExhibitionSchedule
    TEST(GuidedTourAudioGuideSpecialEventAndSchedule) {
        ExhibitionHall hall1(1, "Hall 1", 1, 200.0, 30, 500.0);
        ExcursionRoute route("RT-1", "Classic Tour");
        route.appendHallStop(hall1, 30);

        GuidedTour tour("TR-1", "English", 2, route);
        CHECK_EQUAL("TR-1", tour.tourId());
        CHECK_THROW(tour.conductTour(), ExhibitionClosedException);
        tour.enrollParticipant();
        tour.enrollParticipant();
        CHECK_EQUAL(2, tour.currentParticipants());
        CHECK_THROW(tour.enrollParticipant(), TicketSoldOutException);
        tour.cancelParticipant();
        tour.conductTour();
        CHECK(tour.isCompleted());

        AudioGuideDevice guide("AG-1", 50, "English", 20);
        CHECK_EQUAL("AG-1", guide.deviceId());
        guide.rentToVisitor("French");
        CHECK(guide.isRented());
        CHECK_EQUAL("French", guide.selectedLanguage());
        CHECK_THROW(guide.rentToVisitor("German"), StaffNotAvailableException);
        guide.playTrack(30);
        guide.returnAndCharge();
        CHECK(!guide.isRented());

        SpecialEvent ev("EV-1", "Lecture", "Education", 1, 10.0);
        CHECK_EQUAL("EV-1", ev.eventId());
        CHECK_EQUAL("Lecture", ev.eventName());
        ev.registerGuest();
        CHECK_EQUAL(1, ev.registeredGuests());

        ExhibitionSchedule sched(2026);
        CHECK_EQUAL(2026, sched.calendarYear());
        sched.scheduleEvent(ev);
        CHECK_EQUAL(std::size_t{1}, sched.totalEvents());
    }

    // 21. Классы DiscountPolicy, Visitor и Ticket
    TEST(DiscountPolicyVisitorAndTicketBehavior) {
        DiscountPolicy policy;
        Visitor child("V-C", "Kid", 10, false, 30.0, false);
        Visitor senior("V-S", "Grandpa", 65, false, 30.0, false);
        CHECK_CLOSE(0.50, policy.calculateDiscountPercent(child.age(), false, false), 0.01);
        CHECK_CLOSE(0.40, policy.calculateDiscountPercent(senior.age(), false, false), 0.01);
        CHECK_CLOSE(100.0, policy.applyGroupDiscount(100.0, 3), 0.01);

        CHECK_THROW(child.payAmount(100.0), InsufficientFundsException);

        Ticket tck("T-1", "V-C", "EX-1", 10.0);
        tck.validateAndUse("EX-1");
        CHECK(tck.isUsed());
        CHECK_THROW(tck.validateAndUse("EX-1"), InvalidTicketException);
        CHECK_THROW(tck.refundTicket(child), InvalidTicketException);
    }

    // 22. Классы MembershipCard, CloakroomTag, VisitorFeedback
    TEST(MembershipCloakroomAndFeedbackEdgeCases) {
        MembershipCard card("MC-1", "V-1", "Silver", 1400);
        CHECK_EQUAL("MC-1", card.cardNumber());
        card.accruePoints(30.0);
        CHECK_EQUAL("Platinum", card.tierName());

        Visitor v1("V-1", "Alice", 25, false, 50.0);
        Visitor v2("V-2", "Bob", 25, false, 50.0);
        CloakroomTag tag(10);
        CHECK_EQUAL(10, tag.tagNumber());
        tag.acceptItems(v1, 2);
        CHECK_EQUAL(2, tag.itemsCount());
        CHECK_THROW(tag.acceptItems(v2, 1), HallOvercapacityException);
        CHECK_THROW(tag.releaseItems(v2), SecurityBreachException);
        tag.releaseItems(v1);

        VisitorFeedback badFb("FB-2", "Bob", "EX-1", 1, "Too crowded");
        CHECK_EQUAL(1, badFb.ratingStars());
        CHECK_EQUAL("EX-1", badFb.exhibitionId());
        CHECK(badFb.requiresManagerAttention());
        CHECK(!badFb.isPositive());
    }

    // 23. Классы Employee, Curator, TourGuide, Restorer, SecurityGuard, HRDepartment
    TEST(StaffClassesAndHRDepartmentEdgeCases) {
        Curator curator("E-1", "Curator", 2000.0, 5, "Renaissance");
        CHECK_EQUAL("Curator", curator.position());
        CHECK_EQUAL("Renaissance", curator.specializationEra());
        curator.endShift();
        CHECK(!curator.isOnDuty());

        TourGuide guide("E-2", "Guide", 1500.0, 3, {"Russian"});
        guide.startShift();
        guide.updateRating(4.0);
        CHECK_CLOSE(4.5, guide.guideRating(), 0.01);

        Restorer restorer("E-3", "Restorer", 2200.0, 10, "Canvas", 2);
        restorer.upgradeCertification();
        CHECK_EQUAL(3, restorer.certificationLevel());

        SecurityGuard guard("E-4", "Guard", 1400.0, 4, "LIC-1", true);
        ExhibitionHall hall(2, "Hall 2", 1, 100.0, 20, 400.0);
        // Назначение на пост вне смены запрещено
        CHECK_THROW(guard.assignToHall(hall), StaffNotAvailableException);
        CHECK_EQUAL(0, guard.assignedHallNumber());
        // После начала смены назначение успешно
        guard.startShift();
        guard.assignToHall(hall);
        CHECK_EQUAL(2, guard.assignedHallNumber());

        HRDepartment hr("Boss", 1);
        hr.hireEmployee(curator);
        CHECK_THROW(hr.hireEmployee(guide), HallOvercapacityException);
        hr.dismissEmployee("E-1");
        CHECK_EQUAL(std::size_t{0}, hr.staffCount());
        CHECK_THROW(hr.dismissEmployee("E-999"), StaffNotAvailableException);
    }

    // 24. Классы RestorationMaterial, ConditionReport, RestorationTask, RestorationWorkshop
    TEST(RestorationLabClassesEdgeCases) {
        RestorationMaterial mat("Resin", 100.0, 2.0, true);
        CHECK_EQUAL("Resin", mat.materialName());
        mat.restockMaterial(50.0);
        CHECK_CLOSE(150.0, mat.quantityGrams(), 0.01);
        CHECK_CLOSE(300.0, mat.calculateStockValue(), 0.01);
        CHECK_THROW(mat.consumeMaterial(500.0), InsufficientFundsException);

        // Все 5 уровней срочности: >=85 -> 1, <85 -> 2, <65 -> 3, <45 -> 4, <25 || cracks -> 5
        ConditionReport r1("R-1", "A-1", "Insp", 90.0, false);
        ConditionReport r2("R-2", "A-2", "Insp", 80.0, false);
        ConditionReport r3("R-3", "A-3", "Insp", 60.0, false);
        ConditionReport r4("R-4", "A-4", "Insp", 40.0, false);
        ConditionReport r5Low("R-5", "A-5", "Insp", 20.0, false);
        ConditionReport r5Cracks("R-6", "A-6", "Insp", 90.0, true);

        CHECK_EQUAL("R-1", r1.reportId());
        CHECK_CLOSE(90.0, r1.recordedCondition(), 0.01);
        CHECK_EQUAL(1, r1.assessUrgencyLevel());
        CHECK_EQUAL(2, r2.assessUrgencyLevel());
        CHECK_EQUAL(3, r3.assessUrgencyLevel());
        CHECK_EQUAL(4, r4.assessUrgencyLevel());
        CHECK_EQUAL(5, r5Low.assessUrgencyLevel());
        CHECK_EQUAL(5, r5Cracks.assessUrgencyLevel());
        CHECK(r1.isFitForTransport());
        CHECK(r2.isFitForTransport());
        CHECK(!r3.isFitForTransport());
        CHECK(!r5Cracks.isFitForTransport());

        RestorationTask task("T-1", "A-1", "E-3", 95.0, 500.0);
        CHECK_CLOSE(290.0, task.calculateActualCost(mat, 10.0, 6.0), 0.01);
    }

    // 25. Классы SecurityCamera, AlarmTrigger, AccessBadge, SecurityControlCenter
    TEST(SecuritySystemClassesEdgeCases) {
        SecurityCamera cam("CAM-1", 1, true);
        CHECK_EQUAL("CAM-1", cam.cameraId());
        cam.startRecording();
        CHECK(cam.isRecording());
        cam.recordFootage(10.0);
        CHECK_CLOSE(25.0, cam.storageUsedGb(), 0.01);
        CHECK_THROW(cam.recordFootage(40.0), HallOvercapacityException);
        cam.archiveAndClearStorage();
        CHECK_CLOSE(0.0, cam.storageUsedGb(), 0.01);

        AlarmTrigger trig("ALM-1", 1);
        CHECK_EQUAL("ALM-1", trig.triggerId());
        trig.armTrigger();
        CHECK(trig.isArmed());

        AccessBadge badge("BDG-1", "E-1", 2);
        CHECK_EQUAL("BDG-1", badge.badgeCode());
        badge.revokeBadge();
        CHECK(badge.isRevoked());
        CHECK_THROW(badge.upgradeClearance(4), SecurityBreachException);

        SecurityControlCenter center("HQ");
        center.registerCamera(cam);
        center.registerAlarm(trig);
        CHECK_EQUAL(std::size_t{1}, center.camerasCount());
        CHECK_EQUAL(std::size_t{1}, center.alarmsCount());
    }

    // 26. Классы MuseumBudget, TicketOffice, DonationGrant, SouvenirItem, GiftShop
    TEST(FinanceAndGiftShopEdgeCases) {
        MuseumBudget budget(2026, 1000.0, 500.0);
        budget.applyStateSubsidy();
        CHECK_CLOSE(1500.0, budget.currentBalance(), 0.01);
        CHECK_CLOSE(500.0, budget.totalRevenue(), 0.01);
        budget.allocateExpense(200.0);
        CHECK_CLOSE(200.0, budget.totalExpenses(), 0.01);
        CHECK_CLOSE(300.0, budget.calculateNetBalance(), 0.01);
        CHECK_THROW(budget.allocateExpense(5000.0), InsufficientFundsException);

        TicketOffice office("BOX-1");
        Exhibition closedExh("EX-CL", "Closed", "Art", 20.0, false);
        ExhibitionHall hall(1, "H1", 1, 100.0, 10, 400.0);
        Visitor vis("V-1", "Guest", 25, false, 100.0);
        CHECK_THROW(office.sellTicket(vis, closedExh, hall, budget), ExhibitionClosedException);

        HistoricalEra era("Modern", 1900, 2000, "Europe");
        Artifact art("A-1", "Art", 1950, 5000.0, 90.0, Dimensions(20, 20, 10, 2), era);
        closedExh.addExhibit(art, hall);
        closedExh.openExhibition();
        Ticket sold = office.sellTicket(vis, closedExh, hall, budget);
        CHECK_EQUAL(1, office.soldTicketsCount());
        office.processTicketRefund(sold, vis, budget);
        office.transferCashToBudget(budget);
        CHECK_CLOSE(0.0, office.cashInRegister(), 0.01);

        RestorationTask rTask("T-1", "A-1", "E-1", 95.0, 800.0);
        DonationGrant grant("G-1", "Sponsor", 1000.0, "Conservation");
        CHECK_EQUAL("G-1", grant.grantId());
        CHECK(grant.canFundRestoration(rTask));
        grant.transferToBudget(budget);
        CHECK(grant.isTransferred());
        CHECK_THROW(grant.transferToBudget(budget), InvalidTicketException);

        MembershipCard silver("MC-S", "V-1", "Silver", 100);
        MembershipCard gold("MC-G", "V-1", "Gold", 600);
        MembershipCard plat("MC-P", "V-1", "Platinum", 2000);
        SouvenirItem item("SKU-1", "Postcard", 10.0, 5);
        CHECK_CLOSE(9.0, item.applyMemberDiscountPrice(silver), 0.01);
        CHECK_CLOSE(8.5, item.applyMemberDiscountPrice(gold), 0.01);
        CHECK_CLOSE(8.0, item.applyMemberDiscountPrice(plat), 0.01);
        item.restockUnits(5);
        CHECK_EQUAL(10, item.stockQuantity());
        CHECK_THROW(item.sellUnits(50), TicketSoldOutException);

        GiftShop shop("Art Shop");
        shop.addSouvenirItem(item);
        CHECK_CLOSE(100.0, shop.calculateInventoryValue(), 0.01);
        CHECK_THROW(shop.purchaseSouvenir(vis, "NON-SKU", 1, budget), ArtifactNotFoundException);
    }

    // 27. Полный цикл работы комплекса Museum (приобретение, выставка, билеты, зарплаты)
    TEST(MuseumFullWorkflowIntegration) {
        Museum museum("Hermitage Branch", 1910, "Minsk");
        CHECK_EQUAL("Hermitage Branch", museum.museumName());
        ExhibitionHall hall(1, "Royal Hall", 1, 400.0, 50, 600.0);
        museum.addExhibitionHall(hall);
        CHECK_EQUAL(50, museum.calculateTotalVisitorCapacity());

        Curator curator("E-1", "Dr. Smirnov", 2000.0, 10, "Antiquity");
        TourGuide guide("E-2", "Olga", 1500.0, 5, {"Russian", "German"});
        Restorer restorer("E-3", "Master Pavel", 2500.0, 15, "Stone", 5);
        SecurityGuard guard("E-4", "Major Igor", 1400.0, 7, "SEC-77", true);

        curator.startShift();
        guide.startShift();
        restorer.startShift();
        guard.startShift();

        museum.hrDepartment().hireEmployee(curator);
        museum.hrDepartment().hireEmployee(guide);
        museum.hrDepartment().hireEmployee(restorer);
        museum.hrDepartment().hireEmployee(guard);
        CHECK_EQUAL(4, museum.hrDepartment().countStaffOnDuty());

        HistoricalEra antEra("Antiquity", -500, 300, "Greece");
        Artifact damagedStatue("ART-500", "Damaged Bust", -200, 120000.0, 30.0,
                               Dimensions(40, 60, 40, 35.0), antEra);
        museum.acquireNewArtifact(damagedStatue, 1, "Ancient marble bust");

        RestorationMaterial marblePaste("Marble Consolidant", 200.0, 2.0, false);
        RestorationWorkshop lab("Stone Lab", 5, 30000.0);
        lab.acceptForRestoration(damagedStatue, restorer);
        CHECK_EQUAL(1, lab.countPendingTasks());
        lab.completeTaskById("TASK-ART-500", damagedStatue, restorer, marblePaste);
        CHECK_EQUAL(0, lab.countPendingTasks());
        CHECK(!damagedStatue.needsRestoration());

        Exhibition exh("EX-ANT", "Antiquity Alive", "History", 25.0, false);
        curator.organizeExhibition(exh, damagedStatue, museum.halls()[0]);
        CHECK_EQUAL(1, curator.curatedExhibitionsCount());
        CHECK(curator.evaluateArtifactCondition(damagedStatue));
        exh.openExhibition();

        TicketOffice boxOffice("BOX-1");
        Visitor guest("V-99", "Guest", 30, false, 200.0, false);
        Ticket soldTicket = boxOffice.sellTicket(guest, exh, museum.halls()[0], museum.budget());
        soldTicket.validateAndUse("EX-ANT");
        CHECK(soldTicket.isUsed());

        GiftShop shop("Shop");
        shop.addSouvenirItem(SouvenirItem("S-1", "Magnet", 10.0, 20));
        shop.purchaseSouvenir(guest, "S-1", 2, museum.budget());
        CHECK_CLOSE(20.0, shop.dailySales(), 0.01);
        CHECK_EQUAL(1, shop.transactionsCount());

        museum.payMonthlyStaffSalaries();
        CHECK(museum.budget().currentBalance() > 100000.0);
        CHECK(!museum.generateAnnualSummaryReport().empty());
    }

    // 28. Проверка отказа куратора и гида при несоответствии специализации или смены
    TEST(CuratorAndGuideQualificationChecks) {
        Curator curator("E-10", "Modernist", 1800.0, 4, "Modern");
        curator.startShift();
        HistoricalEra antEra("Antiquity", -500, 300, "Greece");
        Artifact ancientCoin("C-10", "Drachma", -200, 5000.0, 90.0, Dimensions(5, 5, 1, 0.1), antEra);
        Exhibition exh("EX-10", "Ancient Coins", "Numismatics", 15.0, false);
        ExhibitionHall hall(1, "Coin Hall", 1, 80.0, 25, 300.0);

        CHECK(!curator.canCurateArtifact(ancientCoin));
        CHECK_THROW(curator.organizeExhibition(exh, ancientCoin, hall), StaffNotAvailableException);

        TourGuide guide("E-11", "Anna", 1400.0, 2, {"Russian"});
        guide.startShift();
        ExcursionRoute route("R-1", "Route");
        route.appendHallStop(hall, 15);
        GuidedTour spanishTour("T-SP", "Spanish", 10, route);
        spanishTour.enrollParticipant();
        CHECK_THROW(guide.leadGuidedTour(spanishTour), StaffNotAvailableException);

        GuidedTour russianTour("T-RU", "Russian", 10, route);
        russianTour.enrollParticipant();
        guide.leadGuidedTour(russianTour);
        CHECK_EQUAL(1, guide.conductedToursCount());
    }

    // 29. Проверка квалификации реставратора для шедевров высокой стоимости
    TEST(RestorerMasterpieceQualificationCheck) {
        Restorer juniorRestorer("E-20", "Junior", 1200.0, 1, "Paint", 2);
        juniorRestorer.startShift();
        HistoricalEra era("Renaissance", 1400, 1600, "Italy");
        Artifact masterpiece("M-99", "Priceless Painting", 1500, 500000.0, 35.0,
                             Dimensions(80, 100, 5, 10), era);

        CHECK(!juniorRestorer.isQualifiedFor(masterpiece));
        CHECK_THROW(juniorRestorer.performRestoration(masterpiece, 20.0), StaffNotAvailableException);

        RestorationWorkshop workshop("Lab", 3, 10000.0);
        CHECK_THROW(workshop.acceptForRestoration(masterpiece, juniorRestorer), StaffNotAvailableException);
    }

    // 30. Проверка работы охраны при обходе витрин и реагировании на тревогу
    TEST(SecurityGuardDutyAndIncidentResponse) {
        SecurityGuard guardWithoutRadio("E-30", "Guard", 1300.0, 2, "LIC-30", false);
        DisplayCase showcase("CS-30", Dimensions(50, 50, 50, 20));
        CHECK_THROW(guardWithoutRadio.inspectDisplayCase(showcase), StaffNotAvailableException);

        guardWithoutRadio.startShift();
        guardWithoutRadio.inspectDisplayCase(showcase);
        CHECK(showcase.isLocked());
        CHECK_THROW(guardWithoutRadio.respondToIncident(), StaffNotAvailableException);

        SecurityGuard armedGuard("E-31", "Chief Guard", 1600.0, 6, "LIC-31", true);
        armedGuard.startShift();
        armedGuard.respondToIncident();
        CHECK_EQUAL(1, armedGuard.resolvedIncidentsCount());
    }

    // 31. Проверка переполнения очереди реставрационной мастерской
    TEST(RestorationWorkshopQueueLimit) {
        Restorer master("E-40", "Master", 2500.0, 12, "Universal", 5);
        master.startShift();
        HistoricalEra era("Baroque", 1600, 1750, "Europe");
        Artifact a1("A-1", "Item 1", 1650, 10000.0, 30.0, Dimensions(20, 20, 20, 2), era);
        Artifact a2("A-2", "Item 2", 1660, 10000.0, 30.0, Dimensions(20, 20, 20, 2), era);

        RestorationWorkshop smallLab("Mini Lab", 1, 5000.0);
        smallLab.acceptForRestoration(a1, master);
        CHECK_EQUAL(std::size_t{1}, smallLab.totalTasks());
        CHECK_THROW(smallLab.acceptForRestoration(a2, master), HallOvercapacityException);
        RestorationMaterial glue("Glue", 100.0, 1.0);
        CHECK_THROW(smallLab.completeTaskById("UNKNOWN-TASK", a1, master, glue),
                    ArtifactNotFoundException);
    }

    // 32. Проверка блокировки зала (Lockdown) и сброса сигнализации
    TEST(SecurityLockdownAndEmergencyEvacuation) {
        ExhibitionHall hall(1, "Main Gallery", 1, 300.0, 100, 500.0);
        hall.admitVisitors(45);
        CHECK_EQUAL(45, hall.currentVisitors());

        SecurityControlCenter secCenter("SEC-1");
        secCenter.triggerEmergencyLockdown(hall);
        CHECK(secCenter.isLockdownActive());
        CHECK_EQUAL(0, hall.currentVisitors());

        SecurityGuard guard("E-50", "Officer", 1500.0, 5, "LIC-50", true);
        guard.startShift();
        secCenter.liftLockdown(guard);
        CHECK(!secCenter.isLockdownActive());
    }

    // 33. Полиморфный перехват и проверка реальных геттеров всех исключений из бизнес-методов
    TEST(AllThirteenExceptionsReportsAndPolymorphicCatch) {
        // #1001 ArtifactNotFoundException из StorageVault::withdrawArtifact
        StorageVault vault("V-EX", 2, 3);
        bool caught = false;
        try {
            vault.withdrawArtifact("INV-404");
        } catch (const ArtifactNotFoundException& ex) {
            caught = true;
            CHECK_EQUAL("INV-404", ex.inventoryNumber());
            CHECK_EQUAL(1001, ex.errorCode());
            CHECK_EQUAL("ARTIFACT_NOT_FOUND", ex.category());
            CHECK_EQUAL("[ARTIFACT_NOT_FOUND #1001] Artifact not found: INV-404", ex.formatErrorReport());
        }
        CHECK(caught);

        // #1002 InvalidArtifactDataException полиморфно как MuseumException
        caught = false;
        try {
            Dimensions bad(0.0, 10.0, 10.0, 1.0);
        } catch (const MuseumException& ex) {
            caught = true;
            CHECK_EQUAL(1002, ex.errorCode());
            CHECK_EQUAL("INVALID_ARTIFACT", ex.category());
            CHECK_EQUAL("[INVALID_ARTIFACT #1002] Invalid artifact data: Dimensions and weight must be positive",
                        ex.formatErrorReport());
        }
        CHECK(caught);

        // #1003 HallOvercapacityException из ExhibitionHall::admitVisitors
        ExhibitionHall smallHall(7, "Micro Hall", 1, 50.0, 5, 400.0);
        caught = false;
        try {
            smallHall.admitVisitors(6);
        } catch (const HallOvercapacityException& ex) {
            caught = true;
            CHECK_EQUAL(5, ex.maxCapacity());
            CHECK_EQUAL(1003, ex.errorCode());
            CHECK_EQUAL("OVERCAPACITY", ex.category());
            CHECK_EQUAL("[OVERCAPACITY #1003] Capacity exceeded in Micro Hall (max: 5)", ex.formatErrorReport());
        }
        CHECK(caught);

        // #1004 ClimateOutOfRangeException из ClimateControlUnit::verifyArtifactSafety
        HistoricalEra era("Medieval", 900, 1400, "Europe");
        AncientManuscript ms("MS-EX", "Psalter", 1200, 20000.0, 80.0, Dimensions(20, 30, 5, 2), era,
                             "Latin", 100, "Iron gall", 52.0);
        ClimateSensor wetSensor("S-EX", 20.0, 68.0, 100.0);
        ClimateControlUnit ccu("CCU-EX", 20.0, 45.0, 150.0);
        caught = false;
        try {
            ccu.verifyArtifactSafety(ms, wetSensor);
        } catch (const ClimateOutOfRangeException& ex) {
            caught = true;
            CHECK_CLOSE(68.0, ex.actualValue(), 0.01);
            CHECK_CLOSE(52.0, ex.allowedLimit(), 0.01);
            CHECK_EQUAL(1004, ex.errorCode());
            CHECK_EQUAL("CLIMATE_ALERT", ex.category());
            CHECK_EQUAL("[CLIMATE_ALERT #1004] Climate violation for Humidity", ex.formatErrorReport());
        }
        CHECK(caught);

        // #1005 TicketSoldOutException полиморфно из SpecialEvent::registerGuest
        SpecialEvent ev("EV-EX", "Gala", "Night", 1, 50.0);
        ev.registerGuest();
        caught = false;
        try {
            ev.registerGuest();
        } catch (const MuseumException& ex) {
            caught = true;
            CHECK_EQUAL(1005, ex.errorCode());
            CHECK_EQUAL("TICKET_SOLD_OUT", ex.category());
            CHECK_EQUAL("[TICKET_SOLD_OUT #1005] Sold out: Gala", ex.formatErrorReport());
        }
        CHECK(caught);

        // #1006 InvalidTicketException полиморфно из Ticket::validateAndUse
        Ticket tck("TCK-EX", "V-1", "EX-1", 15.0);
        caught = false;
        try {
            tck.validateAndUse("EX-OTHER");
        } catch (const MuseumException& ex) {
            caught = true;
            CHECK_EQUAL(1006, ex.errorCode());
            CHECK_EQUAL("INVALID_TICKET", ex.category());
            CHECK_EQUAL("[INVALID_TICKET #1006] Invalid or already used ticket: TCK-EX", ex.formatErrorReport());
        }
        CHECK(caught);

        // #1007 InsufficientFundsException из Visitor::payAmount
        Visitor poor("V-P", "Poor Guest", 30, false, 12.5);
        caught = false;
        try {
            poor.payAmount(40.0);
        } catch (const InsufficientFundsException& ex) {
            caught = true;
            CHECK_CLOSE(40.0, ex.requiredAmount(), 0.01);
            CHECK_CLOSE(12.5, ex.availableBalance(), 0.01);
            CHECK_EQUAL(1007, ex.errorCode());
            CHECK_EQUAL("INSUFFICIENT_FUNDS", ex.category());
        }
        CHECK(caught);

        // #1008 RestorationRequiredException из DisplayCase::mountArtifact
        Artifact damaged("A-DMG", "Cracked Bowl", 1100, 5000.0, 27.5, Dimensions(15, 15, 15, 1), era);
        DisplayCase dc("DC-EX", Dimensions(50, 50, 50, 10));
        caught = false;
        try {
            dc.mountArtifact(damaged);
        } catch (const RestorationRequiredException& ex) {
            caught = true;
            CHECK_CLOSE(27.5, ex.currentCondition(), 0.01);
            CHECK_EQUAL(1008, ex.errorCode());
            CHECK_EQUAL("RESTORATION_REQUIRED", ex.category());
            CHECK_EQUAL("[RESTORATION_REQUIRED #1008] Artifact requires restoration: Cracked Bowl",
                        ex.formatErrorReport());
        }
        CHECK(caught);

        // #1009 SecurityBreachException полиморфно из DisplayCase::unmountArtifact
        dc.lockCase();
        caught = false;
        try {
            dc.unmountArtifact();
        } catch (const MuseumException& ex) {
            caught = true;
            CHECK_EQUAL(1009, ex.errorCode());
            CHECK_EQUAL("SECURITY_BREACH", ex.category());
            CHECK_EQUAL("[SECURITY_BREACH #1009] Security breach in zone: DisplayCase DC-EX is locked",
                        ex.formatErrorReport());
        }
        CHECK(caught);

        // #1010 StaffNotAvailableException полиморфно из SecurityGuard::assignToHall
        SecurityGuard offGuard("G-EX", "Ivan", 1200.0, 2, "L-1", true);
        caught = false;
        try {
            offGuard.assignToHall(smallHall);
        } catch (const MuseumException& ex) {
            caught = true;
            CHECK_EQUAL(1010, ex.errorCode());
            CHECK_EQUAL("STAFF_UNAVAILABLE", ex.category());
            CHECK_EQUAL("[STAFF_UNAVAILABLE #1010] Staff member not available or unqualified: Ivan",
                        ex.formatErrorReport());
        }
        CHECK(caught);

        // #1011 ExhibitionClosedException полиморфно из Exhibition::openExhibition
        Exhibition emptyEx("EX-EMPTY", "Empty Show", "Art", 10.0, false);
        caught = false;
        try {
            emptyEx.openExhibition();
        } catch (const MuseumException& ex) {
            caught = true;
            CHECK_EQUAL(1011, ex.errorCode());
            CHECK_EQUAL("EXHIBITION_CLOSED", ex.category());
            CHECK_EQUAL("[EXHIBITION_CLOSED #1011] Exhibition is currently closed: Empty Show (cannot open empty exhibition)",
                        ex.formatErrorReport());
        }
        CHECK(caught);

        // #1012 LoanAgreementViolationException полиморфно из LoanAgreement::validateLoanForArtifact
        PartnerMuseum partner("Louvre", "France", "Paris", 95.0, true);
        LoanAgreement loan("L-EX", "WRONG-ID", 10, 50000.0, partner);
        caught = false;
        try {
            loan.validateLoanForArtifact(ms);
        } catch (const MuseumException& ex) {
            caught = true;
            CHECK_EQUAL(1012, ex.errorCode());
            CHECK_EQUAL("LOAN_VIOLATION", ex.category());
            CHECK_EQUAL("[LOAN_VIOLATION #1012] Loan agreement violation: Artifact inventory number does not match loan agreement",
                        ex.formatErrorReport());
        }
        CHECK(caught);
    }

    // 34. Валидации конструкторов и граничные ветки модуля Artifacts
    TEST(ArtifactsValidationAndEdgeBranches) {
        // Dimensions: все 4 невалидных измерения и все 4 граничные проверки fitsWithin
        Dimensions defDims;
        CHECK_CLOSE(10.0, defDims.widthCm(), 0.01);
        CHECK_THROW(Dimensions(0.0, 10.0, 10.0, 1.0), InvalidArtifactDataException);
        CHECK_THROW(Dimensions(10.0, 0.0, 10.0, 1.0), InvalidArtifactDataException);
        CHECK_THROW(Dimensions(10.0, 10.0, -2.0, 1.0), InvalidArtifactDataException);
        CHECK_THROW(Dimensions(10.0, 10.0, 10.0, 0.0), InvalidArtifactDataException);

        Dimensions d(50.0, 60.0, 40.0, 20.0);
        CHECK(!d.fitsWithin(Dimensions(40.0, 60.0, 40.0, 20.0))); // width fails
        CHECK(!d.fitsWithin(Dimensions(50.0, 50.0, 40.0, 20.0))); // height fails
        CHECK(!d.fitsWithin(Dimensions(50.0, 60.0, 30.0, 20.0))); // depth fails
        CHECK(!d.fitsWithin(Dimensions(50.0, 60.0, 40.0, 10.0))); // weight fails

        // HistoricalEra
        HistoricalEra modernEra("Modern", 1800, 1950, "Europe");
        CHECK_EQUAL("Modern", modernEra.name());
        CHECK_EQUAL(1800, modernEra.startYear());
        CHECK_EQUAL(1950, modernEra.endYear());
        CHECK(!modernEra.isAncient());
        CHECK(!modernEra.containsYear(1799));
        CHECK(modernEra.containsYear(1800));
        CHECK(modernEra.containsYear(1950));
        CHECK(!modernEra.containsYear(1951));
        CHECK_THROW(HistoricalEra("", 100, 200, "EU"), InvalidArtifactDataException);
        CHECK_THROW(HistoricalEra("BadOrder", 500, 100, "EU"), InvalidArtifactDataException);

        // ArtistProfile
        ArtistProfile artist("Monet", "French", 1840, 1926, "Impressionism");
        CHECK_EQUAL(1840, artist.birthYear());
        CHECK_EQUAL(1926, artist.deathYear());
        CHECK(!artist.wasActiveInYear(1853));
        CHECK(artist.wasActiveInYear(1854));
        CHECK(artist.wasActiveInYear(1926));
        CHECK(!artist.wasActiveInYear(1930));
        HistoricalEra futureEra("Future", 2000, 2100, "Global");
        HistoricalEra pastEra("Past", 1000, 1500, "EU");
        CHECK(!artist.matchesEra(futureEra));
        CHECK(!artist.matchesEra(pastEra));
        CHECK_THROW(ArtistProfile("", "French", 1800, 1850, "Art"), InvalidArtifactDataException);
        CHECK_THROW(ArtistProfile("BadDates", "French", 1900, 1850, "Art"), InvalidArtifactDataException);

        // Artifact валидации, clamp при degrade/repair, современная эпоха
        CHECK_THROW(Artifact("", "Title", 1900, 100.0, 50.0, d, modernEra), InvalidArtifactDataException);
        CHECK_THROW(Artifact("ID", "", 1900, 100.0, 50.0, d, modernEra), InvalidArtifactDataException);
        CHECK_THROW(Artifact("ID", "Title", 1900, -1.0, 50.0, d, modernEra), InvalidArtifactDataException);
        CHECK_THROW(Artifact("ID", "Title", 1900, 100.0, -0.1, d, modernEra), InvalidArtifactDataException);
        CHECK_THROW(Artifact("ID", "Title", 1900, 100.0, 100.1, d, modernEra), InvalidArtifactDataException);

        Artifact modArt("MOD-1", "Clock", 1910, 10000.0, 50.0, d, modernEra);
        CHECK_EQUAL("Clock", modArt.title());
        CHECK_CLOSE(500.0, modArt.calculateInsurancePremium(0.05), 0.01);
        modArt.degradeCondition(120.0);
        CHECK_CLOSE(0.0, modArt.conditionPercent(), 0.01);
        modArt.repairCondition(150.0);
        CHECK_CLOSE(100.0, modArt.conditionPercent(), 0.01);

        // Painting: maxLightLux <= 0, отрицательные люксы, техника не Oil, геттеры
        CHECK_THROW(Painting("P-BAD", "Bad", 1900, 1000.0, 80.0, d, modernEra, artist, "Wood", "Tempera", 0.0),
                    InvalidArtifactDataException);
        Painting tempera("P-TMP", "Tempera Work", 1900, 10000.0, 100.0, d, modernEra, artist, "Wood", "Tempera", 120.0);
        CHECK_EQUAL("Wood", tempera.canvasType());
        CHECK_EQUAL("Tempera", tempera.paintMedium());
        CHECK_CLOSE(120.0, tempera.maxLightLux(), 0.01);
        CHECK(!tempera.isLightSafe(-5.0));
        CHECK_CLOSE(10500.0, tempera.evaluateArtisticValue(), 0.01);

        // Sculpture: лёгкая скульптура + малая площадь основания (clamp 0.01 м²)
        Sculpture mini("SC-M", "Figurine", 1920, 5000.0, 80.0, Dimensions(5.0, 10.0, 5.0, 2.0),
                       modernEra, artist, "Bronze", true);
        CHECK(!mini.requiresReinforcedFloor());
        CHECK(mini.isOutdoorSafe());
        CHECK_EQUAL("Monet", mini.artist().fullName());
        CHECK_CLOSE(200.0, mini.calculateFloorLoadKgPerSqM(), 0.01);

        // AncientManuscript: валидации maxHumidityPercent, <30%, геттеры
        CHECK_THROW(AncientManuscript("MS-B1", "LowHum", 1000, 1000.0, 80.0, d, modernEra, "Latin", 10, "Ink", 25.0),
                    InvalidArtifactDataException);
        CHECK_THROW(AncientManuscript("MS-B2", "HighHum", 1000, 1000.0, 80.0, d, modernEra, "Latin", 10, "Ink", 105.0),
                    InvalidArtifactDataException);
        AncientManuscript ms("MS-OK", "Scroll", 1000, 10000.0, 80.0, d, modernEra, "Aramaic", 30, "Carbon", 55.0);
        CHECK_EQUAL("Aramaic", ms.language());
        CHECK_EQUAL("Carbon", ms.inkType());
        CHECK_CLOSE(55.0, ms.maxHumidityPercent(), 0.01);
        CHECK(!ms.isHumiditySafe(25.0));
        CHECK(ms.isHumiditySafe(30.0));
        CHECK(ms.isHumiditySafe(55.0));

        // ArcheologicalFind: все 4 валидации, clamp риска 1.0, yearsSinceDiscovery < 0 -> 0, геттеры
        CHECK_THROW(ArcheologicalFind("AF-1", "T", -100, 1000.0, 50.0, d, modernEra, "", 1950, 2.0, 5),
                    InvalidArtifactDataException);
        CHECK_THROW(ArcheologicalFind("AF-2", "T", -100, 1000.0, 50.0, d, modernEra, "Troy", 1950, -0.5, 5),
                    InvalidArtifactDataException);
        CHECK_THROW(ArcheologicalFind("AF-3", "T", -100, 1000.0, 50.0, d, modernEra, "Troy", 1950, 1.0, 0),
                    InvalidArtifactDataException);
        CHECK_THROW(ArcheologicalFind("AF-4", "T", -100, 1000.0, 50.0, d, modernEra, "Troy", 1950, 1.0, 11),
                    InvalidArtifactDataException);
        CHECK_THROW(ArcheologicalFind("AF-5", "T", 500, 1000.0, 50.0, d, modernEra, "Troy", 400, 1.0, 5),
                    InvalidArtifactDataException);

        ArcheologicalFind fragile("AF-OK", "Glass Shard", -200, 10000.0, 0.0, d, modernEra, "Troy", 1980, 3.5, 10);
        CHECK_EQUAL(1980, fragile.discoveryYear());
        CHECK_CLOSE(3.5, fragile.soilDepthMeters(), 0.01);
        CHECK_CLOSE(1.0, fragile.calculateTransportRisk(), 0.001);
        CHECK_EQUAL(0, fragile.yearsSinceDiscovery(1970));
    }

    // 35. Полиморфный вызов calculateInsurancePremium через const Artifact& / const Artifact*
    TEST(ArtifactsPolymorphicInsurancePremium) {
        Dimensions d(30.0, 40.0, 10.0, 5.0);
        HistoricalEra ancient("Antiquity", -400, 300, "Greece"); // multiplier 1.35
        HistoricalEra modern("Modern", 1800, 1950, "France");    // multiplier 1.0
        ArtistProfile painter("Da Vinci", "Italian", 1452, 1519, "Renaissance");

        Artifact baseAncient("B-1", "Coin", -100, 10000.0, 90.0, d, ancient);
        Painting canvas("P-1", "Portrait", 1890, 10000.0, 90.0, d, modern, painter);
        AncientManuscript codex("M-1", "Codex", 200, 10000.0, 90.0, d, ancient, "Greek", 60, "Ink", 50.0);
        ArcheologicalFind lowFrag("AF-L", "Bronze Pin", 1850, 10000.0, 90.0, d, modern, "Site", 1900, 1.0, 2);
        ArcheologicalFind highFrag("AF-H", "Ceramic Urn", 1850, 10000.0, 90.0, d, modern, "Site", 1900, 1.0, 8);

        const Artifact* pBase = &baseAncient;
        const Artifact* pPaint = &canvas;
        const Artifact* pMs = &codex;
        const Artifact* pLow = &lowFrag;
        const Artifact* pHigh = &highFrag;

        // Artifact (ancient): 10000 * 0.10 * 1.35 = 1350
        CHECK_CLOSE(1350.0, pBase->calculateInsurancePremium(0.10), 0.01);

        // Painting (modern): без стекла 1000 * 1.15 = 1150; со стеклом 1000 * 0.90 = 900
        CHECK_CLOSE(1150.0, pPaint->calculateInsurancePremium(0.10), 0.01);
        canvas.installProtectiveGlass();
        CHECK_CLOSE(900.0, pPaint->calculateInsurancePremium(0.10), 0.01);

        // AncientManuscript (ancient): неоцифрованный 1350 * 1.20 = 1620; оцифрованный 1350 * 0.95 = 1282.5
        CHECK_CLOSE(1620.0, pMs->calculateInsurancePremium(0.10), 0.01);
        codex.digitizeManuscript();
        CHECK_CLOSE(1282.5, pMs->calculateInsurancePremium(0.10), 0.01);

        // ArcheologicalFind (modern): fragility 2 -> 1000 * 1.10 = 1100; fragility 8 -> 1000 * 1.40 = 1400
        CHECK_CLOSE(1100.0, pLow->calculateInsurancePremium(0.10), 0.01);
        CHECK_CLOSE(1400.0, pHigh->calculateInsurancePremium(0.10), 0.01);

        // Отрицательная ставка через базовую ссылку
        const Artifact& refPaint = canvas;
        const Artifact& refMs = codex;
        const Artifact& refFind = highFrag;
        CHECK_THROW(refPaint.calculateInsurancePremium(-0.01), InvalidArtifactDataException);
        CHECK_THROW(refMs.calculateInsurancePremium(-0.01), InvalidArtifactDataException);
        CHECK_THROW(refFind.calculateInsurancePremium(-0.01), InvalidArtifactDataException);
    }

    // 36. ClimateSensor offline и точные пределы ClimateOutOfRangeException в ClimateControlUnit
    TEST(ClimateSensorDisconnectAndExactClimateLimits) {
        // Валидации конструкторов
        CHECK_THROW(ClimateSensor("", 20.0, 45.0, 100.0), InvalidArtifactDataException);
        CHECK_THROW(ClimateSensor("S-1", 20.0, -1.0, 100.0), InvalidArtifactDataException);
        CHECK_THROW(ClimateSensor("S-2", 20.0, 101.0, 100.0), InvalidArtifactDataException);
        CHECK_THROW(ClimateSensor("S-3", 20.0, 45.0, -5.0), InvalidArtifactDataException);

        ClimateSensor sensor("S-10", 20.0, 45.0, 120.0);
        CHECK_THROW(sensor.updateReadings(20.0, -1.0, 100.0), InvalidArtifactDataException);
        CHECK_THROW(sensor.updateReadings(20.0, 105.0, 100.0), InvalidArtifactDataException);
        CHECK_THROW(sensor.updateReadings(20.0, 45.0, -1.0), InvalidArtifactDataException);

        CHECK_THROW(sensor.isWithinNorms(25.0, 20.0, 50.0, 150.0), InvalidArtifactDataException);
        CHECK_THROW(sensor.isWithinNorms(18.0, 24.0, -5.0, 150.0), InvalidArtifactDataException);
        CHECK_THROW(sensor.isWithinNorms(18.0, 24.0, 105.0, 150.0), InvalidArtifactDataException);
        CHECK_THROW(sensor.isWithinNorms(18.0, 24.0, 50.0, -10.0), InvalidArtifactDataException);

        // Проверка каждой границы isWithinNorms по отдельности
        sensor.updateReadings(15.0, 45.0, 100.0);
        CHECK(!sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));
        sensor.updateReadings(26.0, 45.0, 100.0);
        CHECK(!sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));
        sensor.updateReadings(20.0, 60.0, 100.0);
        CHECK(!sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));
        sensor.updateReadings(20.0, 45.0, 200.0);
        CHECK(!sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));
        sensor.updateReadings(20.0, 45.0, 100.0);
        CHECK(sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));

        // Отключение датчика -> isWithinNorms() == false
        sensor.disconnectSensor();
        CHECK(!sensor.isOnline());
        CHECK(!sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));
        // Калибровка возвращает датчик в online
        sensor.calibrateSensor();
        CHECK(sensor.isOnline());
        CHECK(sensor.isWithinNorms(18.0, 24.0, 55.0, 150.0));

        // ClimateControlUnit валидации и геттеры
        CHECK_THROW(ClimateControlUnit("", 20.0, 45.0, 150.0), InvalidArtifactDataException);
        CHECK_THROW(ClimateControlUnit("U", 20.0, -1.0, 150.0), InvalidArtifactDataException);
        CHECK_THROW(ClimateControlUnit("U", 20.0, 101.0, 150.0), InvalidArtifactDataException);
        CHECK_THROW(ClimateControlUnit("U", 20.0, 45.0, 0.0), InvalidArtifactDataException);

        ClimateControlUnit unit("CCU-9", 21.0, 46.0, 160.0);
        CHECK_EQUAL("CCU-9", unit.unitId());
        CHECK_CLOSE(160.0, unit.maxLightLux(), 0.01);

        // verifyArtifactSafety: < 30% -> allowedLimit() == 30.0; > max -> allowedLimit() == max
        HistoricalEra era("Medieval", 800, 1400, "Europe");
        AncientManuscript ms("MS-CL", "Codex", 1100, 40000.0, 80.0, Dimensions(20, 30, 5, 2), era,
                             "Latin", 100, "Ink", 52.0);
        sensor.updateReadings(20.0, 22.0, 100.0);
        bool caughtLow = false;
        try {
            unit.verifyArtifactSafety(ms, sensor);
        } catch (const ClimateOutOfRangeException& ex) {
            caughtLow = true;
            CHECK_CLOSE(22.0, ex.actualValue(), 0.01);
            CHECK_CLOSE(30.0, ex.allowedLimit(), 0.01);
        }
        CHECK(caughtLow);

        sensor.updateReadings(20.0, 61.0, 100.0);
        bool caughtHigh = false;
        try {
            unit.verifyArtifactSafety(ms, sensor);
        } catch (const ClimateOutOfRangeException& ex) {
            caughtHigh = true;
            CHECK_CLOSE(61.0, ex.actualValue(), 0.01);
            CHECK_CLOSE(52.0, ex.allowedLimit(), 0.01);
        }
        CHECK(caughtHigh);

        // verifyPaintingLight: без стекла -> maxLightLux; со стеклом -> maxLightLux * 1.25
        ArtistProfile painter("Titian", "Italian", 1488, 1576, "Renaissance");
        Painting p("P-CL", "Venus", 1538, 100000.0, 85.0, Dimensions(80, 60, 5, 8), era, painter,
                   "Linen", "Oil", 160.0);
        sensor.updateReadings(20.0, 45.0, 180.0);
        bool caughtNoGlass = false;
        try {
            unit.verifyPaintingLight(p, sensor);
        } catch (const ClimateOutOfRangeException& ex) {
            caughtNoGlass = true;
            CHECK_CLOSE(180.0, ex.actualValue(), 0.01);
            CHECK_CLOSE(160.0, ex.allowedLimit(), 0.01);
        }
        CHECK(caughtNoGlass);

        p.installProtectiveGlass();
        unit.verifyPaintingLight(p, sensor); // 180 <= 160 * 1.25 = 200 -> безопасно
        sensor.updateReadings(20.0, 45.0, 215.0);
        bool caughtWithGlass = false;
        try {
            unit.verifyPaintingLight(p, sensor);
        } catch (const ClimateOutOfRangeException& ex) {
            caughtWithGlass = true;
            CHECK_CLOSE(215.0, ex.actualValue(), 0.01);
            CHECK_CLOSE(200.0, ex.allowedLimit(), 0.01);
        }
        CHECK(caughtWithGlass);
    }

    // 37. RAII, перемещение и блокировки DisplayCase
    TEST(DisplayCaseRaiiMoveAndLockSemantics) {
        CHECK_THROW(DisplayCase("", Dimensions(50, 50, 50, 10)), InvalidArtifactDataException);

        HistoricalEra era("Classic", 1700, 1850, "Europe");
        Artifact art1("DC-A1", "Crown", 1750, 80000.0, 90.0, Dimensions(20, 20, 20, 2), era);
        Artifact art2("DC-A2", "Scepter", 1760, 70000.0, 88.0, Dimensions(15, 40, 15, 1.5), era);

        // RAII: деструктор снимает флаг isOnDisplay
        {
            DisplayCase scoped("DC-SCOPED", Dimensions(50, 50, 50, 10), true, false);
            CHECK_EQUAL("DC-SCOPED", scoped.caseId());
            CHECK(scoped.hasAlarm());
            CHECK(!scoped.isHermetic());
            CHECK(!scoped.isSuitableForFragile());
            CHECK_CLOSE(50.0, scoped.maxDimensions().widthCm(), 0.01);
            scoped.mountArtifact(art1);
            CHECK(art1.isOnDisplay());
        }
        CHECK(!art1.isOnDisplay());

        // Move-конструктор
        DisplayCase source("DC-SRC", Dimensions(60, 60, 60, 15), false, true);
        CHECK(!source.isSuitableForFragile());
        source.mountArtifact(art1);
        source.lockCase();
        DisplayCase moved(std::move(source));
        CHECK(source.placedArtifact() == nullptr);
        CHECK(!source.isLocked());
        CHECK_EQUAL(&art1, moved.placedArtifact());
        CHECK(moved.isLocked());
        CHECK(art1.isOnDisplay());

        // mountArtifact на запертую витрину -> SecurityBreachException
        CHECK_THROW(moved.mountArtifact(art2), SecurityBreachException);
        // mountArtifact на занятую незапертую витрину -> HallOvercapacityException
        moved.unlockCase();
        CHECK_THROW(moved.mountArtifact(art2), HallOvercapacityException);

        // Move-присваивание на занятую витрину: прежний экспонат снимается с экспозиции
        DisplayCase target("DC-TGT", Dimensions(60, 60, 60, 15), true, true);
        target.mountArtifact(art2);
        CHECK(art2.isOnDisplay());
        target = std::move(moved);
        CHECK(!art2.isOnDisplay());
        CHECK(art1.isOnDisplay());
        CHECK_EQUAL(&art1, target.placedArtifact());
        CHECK(moved.placedArtifact() == nullptr);

        // Move-присваивание на пустую витрину и unmount пустой витрины
        DisplayCase emptyTarget("DC-EMP", Dimensions(60, 60, 60, 15));
        emptyTarget.unmountArtifact(); // пустая незапертая -> no-op
        emptyTarget = std::move(target);
        CHECK_EQUAL(&art1, emptyTarget.placedArtifact());
        emptyTarget.unmountArtifact();
        CHECK(!art1.isOnDisplay());
        CHECK(emptyTarget.placedArtifact() == nullptr);
    }

    // 38. LightingSystem, ExhibitionHall и StorageVault: все граничные ветки
    TEST(LightingSystemExhibitionHallAndStorageVaultDeep) {
        // LightingSystem валидации
        CHECK_THROW(LightingSystem("", 10, 100.0, 50), InvalidArtifactDataException);
        CHECK_THROW(LightingSystem("L", 0, 100.0, 50), InvalidArtifactDataException);
        CHECK_THROW(LightingSystem("L", 10, -1.0, 50), InvalidArtifactDataException);
        CHECK_THROW(LightingSystem("L", 10, 100.0, -1), InvalidArtifactDataException);
        CHECK_THROW(LightingSystem("L", 10, 100.0, 101), InvalidArtifactDataException);

        // Все 4 ветки расчёта maxLux_ в конструкторе
        LightingSystem lsPartial("L-P", 10, 100.0, 50);
        CHECK_EQUAL("L-P", lsPartial.systemId());
        CHECK_EQUAL(10, lsPartial.lampCount());
        CHECK_CLOSE(200.0, lsPartial.maxLux(), 0.01);

        LightingSystem lsZeroDim("L-ZD", 5, 150.0, 0);
        CHECK_CLOSE(150.0, lsZeroDim.maxLux(), 0.01);
        CHECK_CLOSE(0.0, lsZeroDim.currentLux(), 0.01);

        LightingSystem lsZeroBoth("L-ZB", 5, 0.0, 0);
        CHECK_CLOSE(200.0, lsZeroBoth.maxLux(), 0.01);
        CHECK_CLOSE(0.0, lsZeroBoth.currentLux(), 0.01);

        LightingSystem lsZeroLux("L-ZL", 5, 0.0, 50);
        CHECK_CLOSE(200.0, lsZeroLux.maxLux(), 0.01);
        lsZeroLux.setDimming(-20);
        CHECK_EQUAL(0, lsZeroLux.dimmingPercent());
        lsZeroLux.setDimming(150);
        CHECK_EQUAL(100, lsZeroLux.dimmingPercent());
        CHECK_CLOSE(200.0, lsZeroLux.currentLux(), 0.01);

        // ExhibitionHall валидации, maxVisitors == 0, отрицательное число посетителей, тяжёлая скульптура
        CHECK_THROW(ExhibitionHall(0, "H", 1, 100.0, 10, 500.0), InvalidArtifactDataException);
        CHECK_THROW(ExhibitionHall(1, "", 1, 100.0, 10, 500.0), InvalidArtifactDataException);
        CHECK_THROW(ExhibitionHall(1, "H", 1, 0.0, 10, 500.0), InvalidArtifactDataException);
        CHECK_THROW(ExhibitionHall(1, "H", 1, 100.0, -1, 500.0), InvalidArtifactDataException);
        CHECK_THROW(ExhibitionHall(1, "H", 1, 100.0, 10, 0.0), InvalidArtifactDataException);

        ExhibitionHall zeroCapHall(3, "Closed Vault Hall", 2, 80.0, 0, 200.0);
        CHECK_EQUAL(3, zeroCapHall.hallNumber());
        CHECK_EQUAL("Closed Vault Hall", zeroCapHall.hallName());
        CHECK_EQUAL(2, zeroCapHall.floorNumber());
        CHECK_CLOSE(80.0, zeroCapHall.areaSqMeters(), 0.01);
        CHECK_CLOSE(200.0, zeroCapHall.maxFloorLoadKgPerSqM(), 0.01);
        CHECK_CLOSE(0.0, zeroCapHall.calculateOccupancyPercent(), 0.01);
        CHECK_THROW(zeroCapHall.admitVisitors(-1), HallOvercapacityException);

        HistoricalEra era("Antiquity", -400, 200, "Rome");
        ArtistProfile sc("Master", "Greek", -450, -400, "Classical");
        Sculpture heavy("SH-1", "Colossus", -420, 100000.0, 90.0, Dimensions(100, 200, 100, 400.0), era, sc);
        CHECK(!zeroCapHall.canAccommodateSculpture(heavy));

        // StorageVault валидации, дубликат, извлечение НЕ первого элемента, climateUnit(), securityLevel()
        CHECK_THROW(StorageVault("", 10, 3), InvalidArtifactDataException);
        CHECK_THROW(StorageVault("V", 0, 3), InvalidArtifactDataException);
        CHECK_THROW(StorageVault("V", 10, 0), InvalidArtifactDataException);
        CHECK_THROW(StorageVault("V", 10, 6), InvalidArtifactDataException);

        StorageVault vault("V-MAIN", 5, 4);
        CHECK_EQUAL(5, vault.maxCapacity());
        CHECK_EQUAL(4, vault.securityLevel());
        CHECK_EQUAL("CCU-01", vault.climateUnit().unitId());
        const StorageVault& constVault = vault;
        CHECK_EQUAL("CCU-01", constVault.climateUnit().unitId());
        CHECK_CLOSE(0.0, vault.calculateTotalStoredValue(), 0.01);

        Artifact a1("VA-1", "First", 100, 10000.0, 80.0, Dimensions(10, 10, 10, 1), era);
        Artifact a2("VA-2", "Second", 100, 25000.0, 85.0, Dimensions(10, 10, 10, 1), era);
        a1.setOnDisplay(true);
        vault.depositArtifact(a1);
        CHECK(!a1.isOnDisplay());
        CHECK_THROW(vault.depositArtifact(a1), InvalidArtifactDataException); // дубликат при свободной вместимости
        vault.depositArtifact(a2);
        CHECK(vault.containsArtifact("VA-2"));
        CHECK_CLOSE(35000.0, vault.calculateTotalStoredValue(), 0.01);
        Artifact* secondOut = vault.withdrawArtifact("VA-2"); // извлечение второго (не первого) элемента
        CHECK_EQUAL(&a2, secondOut);
        CHECK_EQUAL(std::size_t{1}, vault.storedCount());
    }

    // 39. StorageRack и TransportCrate: дубликаты, точный вес и не-ударопрочный кофр
    TEST(StorageRackAndTransportCrateDeep) {
        CHECK_THROW(StorageRack("", 3, 100.0), InvalidArtifactDataException);
        CHECK_THROW(StorageRack("R", 0, 100.0), InvalidArtifactDataException);
        CHECK_THROW(StorageRack("R", 3, 0.0), InvalidArtifactDataException);

        HistoricalEra era("Modern", 1800, 1950, "Europe");
        Artifact a1("RK-1", "Bronze Bell", 1850, 10000.0, 90.0, Dimensions(20, 20, 20, 12.5), era);
        Artifact a2("RK-2", "Silver Tray", 1860, 12000.0, 90.0, Dimensions(20, 20, 20, 7.5), era);
        Artifact missing("RK-MISS", "Missing", 1870, 5000.0, 90.0, Dimensions(10, 10, 10, 3.0), era);

        StorageRack rack("R-DEEP", 6, 50.0);
        CHECK_EQUAL(6, rack.shelfCount());
        CHECK_CLOSE(50.0, rack.maxWeightKg(), 0.01);
        rack.placeOnShelf(a1);
        CHECK_THROW(rack.placeOnShelf(a1), InvalidArtifactDataException); // дубликат при доступном весе
        rack.placeOnShelf(a2);
        CHECK_EQUAL(2, rack.storedCount());
        CHECK_CLOSE(20.0, rack.currentWeightKg(), 0.01);
        CHECK_CLOSE(30.0, rack.remainingWeightCapacityKg(), 0.01);

        CHECK_THROW(rack.removeFromShelf(missing), ArtifactNotFoundException);
        rack.removeFromShelf(a1); // остаётся a2 -> ветка !empty
        CHECK_EQUAL(1, rack.storedCount());
        CHECK_CLOSE(7.5, rack.currentWeightKg(), 0.01);
        rack.removeFromShelf(a2); // опустел -> ветка empty -> 0.0
        CHECK_EQUAL(0, rack.storedCount());
        CHECK_CLOSE(0.0, rack.currentWeightKg(), 0.01);

        // TransportCrate: пустой ID, занятый кофр, isShockproof == false
        CHECK_THROW(TransportCrate("", Dimensions(50, 50, 50, 20)), InvalidArtifactDataException);
        TransportCrate plainCrate("CR-PLAIN", Dimensions(50, 50, 50, 25.0), false, false);
        CHECK(!plainCrate.isShockproof());
        CHECK(!plainCrate.isClimateSealed());
        CHECK_CLOSE(30.5, plainCrate.calculateGrossWeightKg(a1), 0.01); // 12.5 + 18.0 (без +7.0)
        plainCrate.packArtifact(a1);
        CHECK_THROW(plainCrate.packArtifact(a2), HallOvercapacityException); // занятый кофр
    }

    // 40. PartnerMuseum и LoanAgreement: все ветки валидации и возврата
    TEST(PartnerMuseumAndLoanAgreementDeep) {
        CHECK_THROW(PartnerMuseum("", "UK", "London", 80.0, true), InvalidArtifactDataException);

        PartnerMuseum highClamped("British Museum", "UK", "London", 150.0, true);
        CHECK_EQUAL("UK", highClamped.country());
        CHECK_EQUAL("London", highClamped.city());
        CHECK_CLOSE(100.0, highClamped.reliabilityRating(), 0.01);
        highClamped.upgradeRating(10.0);
        CHECK_CLOSE(100.0, highClamped.reliabilityRating(), 0.01);
        highClamped.upgradeRating(-5.0);
        CHECK_CLOSE(100.0, highClamped.reliabilityRating(), 0.01);

        PartnerMuseum lowClamped("Local Museum", "UK", "York", -20.0, true);
        CHECK_CLOSE(0.0, lowClamped.reliabilityRating(), 0.01);
        lowClamped.penalizeRating(10.0);
        CHECK_CLOSE(0.0, lowClamped.reliabilityRating(), 0.01);
        lowClamped.penalizeRating(-5.0);
        CHECK_CLOSE(0.0, lowClamped.reliabilityRating(), 0.01);
        CHECK(!lowClamped.isEligibleForHighValueLoan(10000.0)); // рейтинг < 50

        PartnerMuseum midPartner("Mid Gallery", "Italy", "Milan", 65.0, true);
        CHECK(midPartner.isEligibleForHighValueLoan(20000.0));  // <50k и рейтинг >=50
        CHECK(!midPartner.isEligibleForHighValueLoan(60000.0)); // >=50k и рейтинг <80

        // LoanAgreement валидации конструктора
        CHECK_THROW(LoanAgreement("", "A-1", 10, 1000.0, highClamped), InvalidArtifactDataException);
        CHECK_THROW(LoanAgreement("L-1", "", 10, 1000.0, highClamped), InvalidArtifactDataException);
        CHECK_THROW(LoanAgreement("L-1", "A-1", 0, 1000.0, highClamped), InvalidArtifactDataException);
        CHECK_THROW(LoanAgreement("L-1", "A-1", 10, -10.0, highClamped), InvalidArtifactDataException);

        HistoricalEra era("Classic", 1700, 1850, "France");
        Artifact goodArt("LN-A1", "Clock", 1780, 60000.0, 90.0, Dimensions(20, 30, 15, 4), era);
        Artifact badArt("LN-A2", "Broken Clock", 1780, 60000.0, 25.0, Dimensions(20, 30, 15, 4), era);

        // validateLoanForArtifact: несовпадение ID, аварийный, низкий рейтинг, малый залог (<20%)
        LoanAgreement wrongIdLoan("L-W1", "OTHER-ID", 20, 20000.0, highClamped);
        CHECK_THROW(wrongIdLoan.validateLoanForArtifact(goodArt), LoanAgreementViolationException);

        LoanAgreement damagedLoan("L-W2", "LN-A2", 20, 20000.0, highClamped);
        CHECK_THROW(damagedLoan.validateLoanForArtifact(badArt), RestorationRequiredException);

        LoanAgreement lowRatingLoan("L-W3", "LN-A1", 20, 20000.0, midPartner);
        CHECK_THROW(lowRatingLoan.validateLoanForArtifact(goodArt), LoanAgreementViolationException);

        LoanAgreement smallDepositLoan("L-W4", "LN-A1", 20, 10000.0, highClamped); // < 20% от 60000 (12000)
        CHECK_THROW(smallDepositLoan.validateLoanForArtifact(goodArt), LoanAgreementViolationException);

        // Успешный возврат без повреждений + синхронизация внутреннего partner_ + ошибки повторного/чужого возврата
        PartnerMuseum prado("Prado", "Spain", "Madrid", 85.0, true);
        LoanAgreement validLoan("L-OK", "LN-A1", 30, 15000.0, prado);
        CHECK_EQUAL("LN-A1", validLoan.artifactId());
        CHECK_EQUAL(30, validLoan.durationDays());
        CHECK_CLOSE(15000.0, validLoan.insuranceDeposit(), 0.01);
        validLoan.validateLoanForArtifact(goodArt);

        CHECK_THROW(validLoan.completeReturn(highClamped, false), LoanAgreementViolationException); // чужой партнёр
        validLoan.completeReturn(prado, false);
        CHECK(validLoan.isReturned());
        CHECK_CLOSE(88.0, prado.reliabilityRating(), 0.01);
        CHECK_CLOSE(88.0, validLoan.partner().reliabilityRating(), 0.01);
        CHECK_THROW(validLoan.completeReturn(prado, false), LoanAgreementViolationException); // повторный возврат
    }

    // 41. CatalogEntry и CollectionCatalog: все ветки поиска, публикации и дубликатов
    TEST(CatalogEntryAndCollectionCatalogDeep) {
        CHECK_THROW(CatalogEntry("", "A-1", 1, "Desc"), InvalidArtifactDataException);
        CHECK_THROW(CatalogEntry("C-1", "", 1, "Desc"), InvalidArtifactDataException);
        CHECK_THROW(CatalogEntry("C-1", "A-1", 0, "Desc"), InvalidArtifactDataException);

        CatalogEntry entry("CAT-99", "ART-77", 2, "Silver goblet");
        CHECK_EQUAL("CAT-99", entry.entryCode());
        CHECK_EQUAL("ART-77", entry.artifactId());
        CHECK_EQUAL("Silver goblet", entry.scientificDescription());
        CHECK(!entry.isPublishedOnline());
        CHECK_THROW(entry.relocateToHall(0), InvalidArtifactDataException);
        CHECK_THROW(entry.relocateToHall(-3), InvalidArtifactDataException);

        CHECK(!entry.matchesSearchQuery(""));
        CHECK(entry.matchesSearchQuery("CAT-99"));
        CHECK(entry.matchesSearchQuery("ART-77"));
        CHECK(entry.matchesSearchQuery("goblet"));
        CHECK(!entry.matchesSearchQuery("marble"));

        CHECK_THROW(CollectionCatalog("", 2026), InvalidArtifactDataException);
        CHECK_THROW(CollectionCatalog("Main", 1850), InvalidArtifactDataException);

        HistoricalEra era("Modern", 1800, 1950, "EU");
        Artifact a1("C-1", "Item 1", 1890, 5000.0, 90.0, Dimensions(10, 10, 10, 1), era);
        Artifact a2("C-2", "Item 2", 1900, 6000.0, 90.0, Dimensions(10, 10, 10, 1), era);

        CollectionCatalog cat("State Catalog", 2026);
        CHECK_EQUAL("State Catalog", cat.catalogTitle());
        CHECK_EQUAL(2026, cat.lastUpdatedYear());
        cat.registerArtifact(a1, 1, "Published goblet", true);
        cat.registerArtifact(a2, 2, "Draft ring", false);
        CHECK_THROW(cat.registerArtifact(a2, 2, "Duplicate", true), InvalidArtifactDataException);
        CHECK_EQUAL(std::size_t{2}, cat.totalEntries());
        CHECK_EQUAL(std::size_t{2}, cat.entries().size());
        CHECK_EQUAL(1, cat.countPublishedEntries());
        CHECK_EQUAL("CAT-C-2", cat.findEntryByArtifactId("C-2").entryCode());
        CHECK(!cat.findEntryByArtifactId("C-2").isPublishedOnline());
        CHECK_EQUAL(std::size_t{0}, cat.searchEntries("nonexistent").size());
    }

    // 42. ExhibitionsAndEvents: все граничные ветки 6 классов
    TEST(ExhibitionsRoutesToursAudioGuidesEventsScheduleDeep) {
        // Exhibition: валидации, addExhibit ошибки, все 4 комбинации цен
        CHECK_THROW(Exhibition("", "T", "Art", 10.0, false), InvalidArtifactDataException);
        CHECK_THROW(Exhibition("E", "", "Art", 10.0, false), InvalidArtifactDataException);
        CHECK_THROW(Exhibition("E", "T", "Art", -5.0, false), InvalidArtifactDataException);

        HistoricalEra era("Modern", 1800, 1950, "EU");
        Artifact okArt("EXA-1", "Vase", 1900, 10000.0, 90.0, Dimensions(10, 10, 10, 1), era);
        Artifact dmgArt("EXA-2", "Broken", 1900, 10000.0, 20.0, Dimensions(10, 10, 10, 1), era);
        ExhibitionHall okHall(1, "Hall 1", 1, 100.0, 20, 500.0);
        ExhibitionHall zeroHall(2, "Zero Hall", 1, 100.0, 0, 500.0);

        Exhibition perm("EX-P", "Permanent", "Classic", 20.0, false);
        CHECK_EQUAL("EX-P", perm.exhibitionId());
        CHECK_EQUAL("Permanent", perm.title());
        CHECK_EQUAL("Classic", perm.theme());
        CHECK_CLOSE(20.0, perm.baseTicketPrice(), 0.01);
        CHECK(!perm.isTemporary());
        CHECK_THROW(perm.addExhibit(dmgArt, okHall), RestorationRequiredException);
        CHECK_THROW(perm.addExhibit(okArt, zeroHall), HallOvercapacityException);
        perm.addExhibit(okArt, okHall);
        CHECK_EQUAL(std::size_t{1}, perm.exhibitsCount());
        CHECK_THROW(perm.addExhibit(okArt, okHall), InvalidArtifactDataException); // дубликат
        CHECK_CLOSE(20.0, perm.calculateExhibitionPrice(false), 0.01);
        CHECK_CLOSE(32.0, perm.calculateExhibitionPrice(true), 0.01);

        Exhibition temp("EX-T", "Temporary", "Modern", 20.0, true);
        CHECK(temp.isTemporary());
        CHECK_CLOSE(25.0, temp.calculateExhibitionPrice(false), 0.01);
        CHECK_CLOSE(40.0, temp.calculateExhibitionPrice(true), 0.01);

        // ExcursionRoute: валидации, clamp <5 мин, 2 остановки
        CHECK_THROW(ExcursionRoute("", "Title"), InvalidArtifactDataException);
        CHECK_THROW(ExcursionRoute("R-1", ""), InvalidArtifactDataException);
        ExcursionRoute route("R-2", "Short Walk");
        CHECK_EQUAL("Short Walk", route.routeTitle());
        route.appendHallStop(okHall, 2); // clamp -> 5
        CHECK_EQUAL(5, route.durationMinutes());
        route.appendHallStop(zeroHall, 15);
        CHECK_EQUAL(20, route.durationMinutes());
        CHECK_EQUAL(std::size_t{2}, route.stopsCount());
        CHECK(route.includesHall(2));

        // GuidedTour: валидации, пустой маршрут, cancel при 0, операции после завершения
        ExcursionRoute emptyRoute("R-E", "Empty");
        CHECK_THROW(GuidedTour("", "EN", 5, route), InvalidArtifactDataException);
        CHECK_THROW(GuidedTour("T", "", 5, route), InvalidArtifactDataException);
        CHECK_THROW(GuidedTour("T", "EN", 0, route), InvalidArtifactDataException);

        GuidedTour emptyRouteTour("GT-E", "EN", 5, emptyRoute);
        emptyRouteTour.enrollParticipant();
        CHECK_THROW(emptyRouteTour.conductTour(), ExhibitionClosedException); // нет остановок

        GuidedTour tour("GT-1", "Russian", 3, route);
        CHECK_EQUAL("Russian", tour.language());
        CHECK_EQUAL(3, tour.maxParticipants());
        CHECK_EQUAL("R-2", tour.route().routeId());
        CHECK_EQUAL(3, tour.availableSpots());
        tour.cancelParticipant(); // 0 -> остаётся 0
        CHECK_EQUAL(0, tour.currentParticipants());
        tour.enrollParticipant();
        CHECK_EQUAL(2, tour.availableSpots());
        tour.conductTour();
        CHECK_THROW(tour.enrollParticipant(), ExhibitionClosedException);
        CHECK_THROW(tour.cancelParticipant(), ExhibitionClosedException);
        CHECK_THROW(tour.conductTour(), ExhibitionClosedException);

        // AudioGuideDevice: валидации, низкий заряд, playTrack без аренды / <=0 / при 0%
        CHECK_THROW(AudioGuideDevice("", 50, "RU", 10), InvalidArtifactDataException);
        CHECK_THROW(AudioGuideDevice("AG", 50, "RU", -1), InvalidArtifactDataException);

        AudioGuideDevice lowBat("AG-LOW", 10, "RU", 5);
        CHECK(lowBat.needsCharging());
        CHECK_EQUAL(5, lowBat.loadedTracksCount());
        CHECK_THROW(lowBat.rentToVisitor("EN"), StaffNotAvailableException);

        AudioGuideDevice ag("AG-OK", 20, "RU", 10);
        CHECK(!ag.needsCharging());
        CHECK_THROW(ag.playTrack(10), InvalidTicketException); // не арендован
        ag.rentToVisitor("EN");
        CHECK_THROW(ag.playTrack(0), InvalidArtifactDataException);
        CHECK_THROW(ag.playTrack(-5), InvalidArtifactDataException);
        ag.playTrack(1); // drain = max(1, 0) = 1 -> 19%
        CHECK_EQUAL(19, ag.batteryPercent());
        ag.playTrack(60); // drain = 30 -> clamp to 0%
        CHECK_EQUAL(0, ag.batteryPercent());
        CHECK_THROW(ag.playTrack(5), StaffNotAvailableException); // батарея 0%

        // SpecialEvent: валидации, выручка, isSoldOut, переполнение
        CHECK_THROW(SpecialEvent("", "N", "T", 5, 10.0), InvalidArtifactDataException);
        CHECK_THROW(SpecialEvent("E", "", "T", 5, 10.0), InvalidArtifactDataException);
        CHECK_THROW(SpecialEvent("E", "N", "T", 0, 10.0), InvalidArtifactDataException);
        CHECK_THROW(SpecialEvent("E", "N", "T", 5, -1.0), InvalidArtifactDataException);

        SpecialEvent ev("EV-2", "Night Jazz", "Concert", 2, 35.0);
        CHECK_EQUAL("Concert", ev.eventType());
        CHECK_EQUAL(2, ev.maxGuests());
        CHECK_CLOSE(35.0, ev.entryFee(), 0.01);
        CHECK(!ev.isSoldOut());
        ev.registerGuest();
        ev.registerGuest();
        CHECK(ev.isSoldOut());
        CHECK_CLOSE(70.0, ev.calculateExpectedRevenue(), 0.01);
        CHECK_THROW(ev.registerGuest(), TicketSoldOutException);

        // ExhibitionSchedule: <1900, дубликаты выставок/событий, openScheduledExhibition, countOpenExhibitions
        CHECK_THROW(ExhibitionSchedule(1800), InvalidArtifactDataException);
        ExhibitionSchedule sched(2026);
        sched.scheduleExhibition(perm);
        sched.scheduleExhibition(temp);
        CHECK_EQUAL(std::size_t{2}, sched.totalExhibitions());
        CHECK_THROW(sched.scheduleExhibition(perm), InvalidArtifactDataException);
        CHECK_THROW(sched.openScheduledExhibition("UNKNOWN"), ArtifactNotFoundException);
        CHECK_THROW(sched.openScheduledExhibition("EX-T"), ExhibitionClosedException); // пустая выставка
        sched.openScheduledExhibition("EX-P");
        CHECK_EQUAL(1, sched.countOpenExhibitions());

        sched.scheduleEvent(ev);
        SpecialEvent ev2("EV-3", "Art Talk", "Lecture", 10, 15.0);
        sched.scheduleEvent(ev2);
        CHECK_EQUAL(std::size_t{2}, sched.totalEvents());
        CHECK_THROW(sched.scheduleEvent(ev), InvalidArtifactDataException);
    }

    // 43. DiscountPolicy, Visitor и Ticket: все ветки льгот, валидации и возврата
    TEST(DiscountPolicyVisitorTicketDeep) {
        // DiscountPolicy валидации
        CHECK_THROW(DiscountPolicy(-0.1, 0.4, 0.5, 10, 0.2), InvalidArtifactDataException);
        CHECK_THROW(DiscountPolicy(1.1, 0.4, 0.5, 10, 0.2), InvalidArtifactDataException);
        CHECK_THROW(DiscountPolicy(0.3, -0.1, 0.5, 10, 0.2), InvalidArtifactDataException);
        CHECK_THROW(DiscountPolicy(0.3, 0.4, 1.5, 10, 0.2), InvalidArtifactDataException);
        CHECK_THROW(DiscountPolicy(0.3, 0.4, 0.5, 10, -0.1), InvalidArtifactDataException);
        CHECK_THROW(DiscountPolicy(0.3, 0.4, 0.5, 0, 0.2), InvalidArtifactDataException);

        DiscountPolicy policy;
        CHECK_THROW(policy.calculateDiscountPercent(-1, false, false), InvalidArtifactDataException);
        CHECK_CLOSE(0.50, policy.calculateDiscountPercent(14, false, false), 0.001);
        CHECK_CLOSE(0.65, policy.calculateDiscountPercent(10, false, true), 0.001);
        CHECK_CLOSE(0.40, policy.calculateDiscountPercent(60, false, false), 0.001);
        CHECK_CLOSE(0.55, policy.calculateDiscountPercent(70, false, true), 0.001);
        CHECK_CLOSE(0.30, policy.calculateDiscountPercent(21, true, false), 0.001);
        CHECK_CLOSE(0.45, policy.calculateDiscountPercent(21, true, true), 0.001);
        CHECK_CLOSE(0.00, policy.calculateDiscountPercent(35, false, false), 0.001);
        CHECK_CLOSE(0.15, policy.calculateDiscountPercent(35, false, true), 0.001);

        // Ограничение максимальной скидки 70%
        DiscountPolicy generous(0.30, 0.40, 0.65, 10, 0.20);
        CHECK_CLOSE(0.70, generous.calculateDiscountPercent(10, false, true), 0.001);
        CHECK_CLOSE(80.0, policy.applyGroupDiscount(100.0, 10), 0.01);
        CHECK_CLOSE(100.0, policy.applyGroupDiscount(100.0, 9), 0.01);
        CHECK_CLOSE(100.0, policy.applyDiscount(100.0, -0.5), 0.01);
        CHECK_CLOSE(30.0, policy.applyDiscount(100.0, 0.95), 0.01);

        // Visitor: валидации, 4 ветки isEligibleForConcession, payAmount(<=0), topUpWallet(<=0)
        CHECK_THROW(Visitor("V-B1", "Bad Age", -1, false, 10.0), InvalidArtifactDataException);
        CHECK_THROW(Visitor("V-B2", "Bad Bal", 20, false, -10.0), InvalidArtifactDataException);

        Visitor child("V-1", "Child", 12, false, 50.0, false);
        Visitor senior("V-2", "Senior", 65, false, 50.0, false);
        Visitor student("V-3", "Student", 20, true, 50.0, true);
        Visitor adult("V-4", "Adult", 35, false, 50.0, false);

        CHECK(child.isEligibleForConcession());
        CHECK(senior.isEligibleForConcession());
        CHECK(student.isEligibleForConcession());
        CHECK(!adult.isEligibleForConcession());
        CHECK_EQUAL("V-3", student.visitorId());
        CHECK_EQUAL("Student", student.fullName());
        CHECK(student.isStudent());
        CHECK(student.hasMembership());

        CHECK_THROW(adult.payAmount(0.0), InvalidArtifactDataException);
        CHECK_THROW(adult.payAmount(-5.0), InvalidArtifactDataException);
        adult.topUpWallet(0.0);
        adult.topUpWallet(-10.0);
        CHECK_CLOSE(50.0, adult.walletBalance(), 0.01);
        adult.topUpWallet(25.0);
        CHECK_CLOSE(75.0, adult.walletBalance(), 0.01);

        // Ticket: валидация, не та выставка, чужой посетитель, повторный возврат, использование после возврата
        CHECK_THROW(Ticket("T-B", "V-1", "EX-1", -1.0), InvalidArtifactDataException);
        Ticket tck("T-10", "V-4", "EX-1", 20.0);
        CHECK_EQUAL("T-10", tck.ticketNumber());
        CHECK_EQUAL("V-4", tck.visitorId());
        CHECK_CLOSE(20.0, tck.finalPrice(), 0.01);
        CHECK(tck.isValidForExhibition("EX-1"));
        CHECK(!tck.isValidForExhibition("EX-2"));
        CHECK_THROW(tck.validateAndUse("EX-2"), InvalidTicketException);
        CHECK_THROW(tck.refundTicket(student), InvalidTicketException); // чужой посетитель
        tck.refundTicket(adult);
        CHECK(tck.isRefunded());
        CHECK_CLOSE(95.0, adult.walletBalance(), 0.01);
        CHECK(!tck.isValidForExhibition("EX-1"));
        CHECK_THROW(tck.refundTicket(adult), InvalidTicketException);      // повторный возврат
        CHECK_THROW(tck.validateAndUse("EX-1"), InvalidTicketException);   // использование после возврата
    }

    // 44. MembershipCard (без даунгрейда), CloakroomTag и VisitorFeedback
    TEST(MembershipCardCloakroomAndFeedbackDeep) {
        MembershipCard card("MC-10", "V-10", "Silver", -50);
        CHECK_EQUAL("V-10", card.holderVisitorId());
        CHECK_EQUAL(0, card.loyaltyPoints());
        CHECK(card.isActive());

        // Silver -> Gold (>=500), затем списание баллов НЕ понижает уровень
        card.accruePoints(0.0);
        card.accruePoints(-20.0);
        CHECK_EQUAL(0, card.loyaltyPoints());
        card.accruePoints(100.0); // +500 баллов -> Gold
        CHECK_EQUAL(500, card.loyaltyPoints());
        CHECK_EQUAL("Gold", card.tierName());

        CHECK_CLOSE(40.0, card.redeemPoints(400), 0.01); // осталось 100 баллов
        CHECK_EQUAL(100, card.loyaltyPoints());
        card.upgradeTierIfEligible();
        CHECK_EQUAL("Gold", card.tierName()); // даунгрейда нет

        // Gold -> Platinum (>=1500), списание баллов также НЕ понижает Platinum
        card.accruePoints(300.0); // +1500 -> 1600 -> Platinum
        CHECK_EQUAL("Platinum", card.tierName());
        CHECK_CLOSE(150.0, card.redeemPoints(1500), 0.01); // осталось 100
        card.accruePoints(10.0);                           // 150 баллов, но статус остаётся Platinum
        CHECK_EQUAL("Platinum", card.tierName());

        // Ошибки redeemPoints и деактивация
        CHECK_THROW(card.redeemPoints(0), InvalidTicketException);
        CHECK_THROW(card.redeemPoints(500), InvalidTicketException);
        card.deactivateCard();
        CHECK(!card.isActive());
        card.accruePoints(100.0); // неактивная -> no-op
        CHECK_EQUAL(150, card.loyaltyPoints());
        CHECK_THROW(card.redeemPoints(10), InvalidTicketException);

        // CloakroomTag: tagNumber <= 0, count <= 0, releaseItems на свободном
        CHECK_THROW(CloakroomTag(0), InvalidArtifactDataException);
        Visitor v("V-10", "Lena", 28, false, 100.0);
        CloakroomTag tag(5);
        CHECK(!tag.isOccupied());
        CHECK_THROW(tag.acceptItems(v, 0), HallOvercapacityException);
        CHECK_THROW(tag.releaseItems(v), SecurityBreachException); // свободный номерок
        tag.acceptItems(v, 3);
        CHECK(tag.isOccupied());
        tag.clearTag();
        CHECK(!tag.isOccupied());
        CHECK_EQUAL(0, tag.itemsCount());

        // VisitorFeedback: 5 / 3 / 1 звёзд, clamp и formatSummary()
        VisitorFeedback fbHigh("F-1", "Alice", "EX-1", 10, "Brilliant!");
        VisitorFeedback fbMid("F-2", "Petr", "EX-1", 3, "Okay");
        VisitorFeedback fbLow("F-3", "Ivan", "EX-1", -2, "Poor lighting");
        CHECK_EQUAL(5, fbHigh.ratingStars());
        CHECK(fbHigh.isPositive());
        CHECK(!fbHigh.requiresManagerAttention());
        CHECK_EQUAL("Alice [5/5]: Brilliant!", fbHigh.formatSummary());

        CHECK_EQUAL(3, fbMid.ratingStars());
        CHECK(!fbMid.isPositive());
        CHECK(!fbMid.requiresManagerAttention());
        CHECK_EQUAL("Petr [3/5]: Okay", fbMid.formatSummary());

        CHECK_EQUAL(1, fbLow.ratingStars());
        CHECK(!fbLow.isPositive());
        CHECK(fbLow.requiresManagerAttention());
        CHECK_EQUAL("Ivan [1/5]: Poor lighting", fbLow.formatSummary());
    }

    // 45. Полиморфный расчёт зарплат без slicing и все ветки StaffAndHR
    TEST(StaffPolymorphicPayrollAndNoSlicing) {
        // Базовый Employee: clamp отрицательных значений, cap +60% при стаже >=20 лет, clone()
        Employee empJunior("EMP-0", "Clerk", "Clerk", -100.0, -5);
        CHECK_CLOSE(0.0, empJunior.baseSalary(), 0.01);
        CHECK_EQUAL(0, empJunior.yearsOfExperience());
        CHECK_EQUAL("EMP-0", empJunior.employeeId());
        CHECK_EQUAL("Clerk", empJunior.fullName());

        Employee empSenior("EMP-1", "Senior Clerk", "Clerk", 1000.0, 25); // cap +60% -> 1600
        CHECK_CLOSE(1600.0, empSenior.calculateMonthlySalary(), 0.01);
        std::shared_ptr<Employee> empCopy = empSenior.clone();
        CHECK_CLOSE(1600.0, empCopy->calculateMonthlySalary(), 0.01);

        // Curator: все 4 ветки учёной степени (PhD, Doctor, Master, пустая) + уникальные выставки + Universal
        Curator curPhd("CUR-1", "Dr. A", 2000.0, 10, "Universal", "PhD in History"); // 2000*1.3 + 300 = 2900
        Curator curDoc("CUR-2", "Dr. B", 2000.0, 0, "Modern", "Doctor of Sciences"); // 2000 + 300 = 2300
        Curator curMas("CUR-3", "Ms. C", 2000.0, 0, "Modern", "Master of Arts");     // 2000 + 150 = 2150
        Curator curNoDeg("CUR-4", "Mr. D", 2000.0, 0, "Modern", "");                 // 2000 + 0 = 2000
        CHECK_EQUAL("PhD in History", curPhd.academicDegree());
        CHECK_CLOSE(2900.0, curPhd.calculateMonthlySalary(), 0.01);
        CHECK_CLOSE(2300.0, curDoc.calculateMonthlySalary(), 0.01);
        CHECK_CLOSE(2150.0, curMas.calculateMonthlySalary(), 0.01);
        CHECK_CLOSE(2000.0, curNoDeg.calculateMonthlySalary(), 0.01);

        HistoricalEra era("Baroque", 1600, 1750, "EU");
        Artifact a1("CA-1", "Art 1", 1650, 10000.0, 90.0, Dimensions(10, 10, 10, 1), era);
        Artifact a2("CA-2", "Art 2", 1660, 10000.0, 20.0, Dimensions(10, 10, 10, 1), era);
        Artifact a3("CA-3", "Art 3", 1670, 10000.0, 90.0, Dimensions(10, 10, 10, 1), era);
        ExhibitionHall hall(1, "Hall 1", 1, 100.0, 30, 500.0);
        Exhibition exh1("EX-U1", "Baroque 1", "Art", 15.0, false);
        Exhibition exh2("EX-U2", "Baroque 2", "Art", 15.0, false);

        CHECK(curPhd.canCurateArtifact(a1)); // Universal
        CHECK(!curPhd.evaluateArtifactCondition(a2));
        CHECK_THROW(curPhd.organizeExhibition(exh1, a1, hall), StaffNotAvailableException); // не на смене
        curPhd.startShift();
        curPhd.organizeExhibition(exh1, a1, hall);
        curPhd.organizeExhibition(exh1, a3, hall); // та же выставка -> счётчик остаётся 1
        CHECK_EQUAL(1, curPhd.curatedExhibitionsCount());
        curPhd.organizeExhibition(exh2, a1, hall); // новая выставка -> счётчик 2
        CHECK_EQUAL(2, curPhd.curatedExhibitionsCount());
        CHECK_CLOSE(3200.0, curPhd.calculateMonthlySalary(), 0.01); // 2900 + 2*150

        // TourGuide: зарплата, смена, clamp рейтинга
        TourGuide guide("TG-1", "Elena", 1000.0, 10, {"Russian", "English"}); // 1000*1.3 + 200 + 4*50 = 1700
        CHECK_CLOSE(1700.0, guide.calculateMonthlySalary(), 0.01);
        ExcursionRoute route("RT-G", "Walk");
        route.appendHallStop(hall, 10);
        GuidedTour tour("GT-G", "Russian", 5, route);
        tour.enrollParticipant();
        CHECK_THROW(guide.leadGuidedTour(tour), StaffNotAvailableException); // вне смены
        guide.updateRating(10.0); // clamp to 5.0 -> (5+5)/2 = 5.0
        CHECK_CLOSE(5.0, guide.guideRating(), 0.01);
        guide.updateRating(-5.0); // clamp to 1.0 -> (5+1)/2 = 3.0
        CHECK_CLOSE(3.0, guide.guideRating(), 0.01);
        CHECK_CLOSE(1600.0, guide.calculateMonthlySalary(), 0.01); // 1300 + 200 + 2*50

        // Restorer: clamp разряда, зарплата, смена, потолок апгрейда 5
        Restorer restLow("RS-L", "Novice", 1000.0, 0, "Wood", -3);
        CHECK_EQUAL(1, restLow.certificationLevel());
        CHECK_EQUAL("Wood", restLow.specialtyMaterial());
        CHECK(restLow.isQualifiedFor(a1)); // обычный предмет < 100000
        CHECK_THROW(restLow.performRestoration(a2, 10.0), StaffNotAvailableException); // вне смены

        Restorer restTop("RS-1", "Master", 2000.0, 10, "Stone", 9); // clamp to 5 -> 2000*1.3 + 2000*0.25 = 3100
        CHECK_EQUAL(5, restTop.certificationLevel());
        restTop.upgradeCertification();
        CHECK_EQUAL(5, restTop.certificationLevel());
        CHECK_CLOSE(3100.0, restTop.calculateMonthlySalary(), 0.01);
        restTop.startShift();
        restTop.performRestoration(a2, 30.0);
        CHECK_EQUAL(1, restTop.restoredItemsCount());

        // SecurityGuard: с рацией / без рации / инциденты
        SecurityGuard guardNoRadio("SG-0", "NoRadio", 1000.0, 0, "LIC-0", false);
        CHECK_EQUAL("LIC-0", guardNoRadio.licenseNumber());
        CHECK(!guardNoRadio.hasRadio());
        CHECK_CLOSE(1100.0, guardNoRadio.calculateMonthlySalary(), 0.01); // 1000 + 100 hazard

        SecurityGuard guardRadio("SG-1", "Chief", 1000.0, 10, "LIC-1", true);
        guardRadio.startShift();
        guardRadio.respondToIncident();
        // 1000*1.3 + 100 hazard + 100 radio + 50 incident = 1550
        CHECK_CLOSE(1550.0, guardRadio.calculateMonthlySalary(), 0.01);

        // HRDepartment: полиморфный ФОТ (отсутствие slicing!), дубликат ID, увольнение не первого
        HRDepartment hr("Director", 10);
        hr.hireEmployee(empSenior);
        hr.hireEmployee(curPhd);
        hr.hireEmployee(guide);
        hr.hireEmployee(restTop);
        hr.hireEmployee(guardRadio);
        CHECK_THROW(hr.hireEmployee(curPhd), InvalidArtifactDataException); // дубликат ID
        CHECK_EQUAL(std::size_t{5}, hr.staffRoster().size());
        CHECK_EQUAL(3, hr.countStaffOnDuty()); // curPhd, restTop, guardRadio

        const double expectedPayroll = empSenior.calculateMonthlySalary() +
                                       curPhd.calculateMonthlySalary() +
                                       guide.calculateMonthlySalary() +
                                       restTop.calculateMonthlySalary() +
                                       guardRadio.calculateMonthlySalary();
        CHECK_CLOSE(expectedPayroll, hr.calculateTotalPayroll(), 0.01);

        hr.dismissEmployee("TG-1"); // не первый элемент
        CHECK_EQUAL(std::size_t{4}, hr.staffCount());

        HRDepartment minQuotaHr("MinHR", 0); // clamp maxStaffQuota -> 1
        minQuotaHr.hireEmployee(empJunior);
        CHECK_THROW(minQuotaHr.hireEmployee(empSenior), HallOvercapacityException);
    }

    // 46. RestorationLab: атомарность executeTask, оценка часов и повторы в мастерской
    TEST(RestorationLabAtomicityAndDeepBranches) {
        RestorationMaterial mat("Glue", -10.0, -5.0, false);
        CHECK_CLOSE(0.0, mat.quantityGrams(), 0.01);
        CHECK_CLOSE(0.0, mat.costPerGram(), 0.01);
        CHECK(!mat.isToxic());
        mat.restockMaterial(0.0);
        mat.restockMaterial(-10.0);
        CHECK_CLOSE(0.0, mat.quantityGrams(), 0.01);
        mat.restockMaterial(100.0);
        CHECK_THROW(mat.consumeMaterial(0.0), InsufficientFundsException);
        CHECK_THROW(mat.consumeMaterial(-5.0), InsufficientFundsException);

        RestorationMaterial toxicMat("Solvent", 50.0, 3.0, true);
        CHECK(toxicMat.isToxic());

        // ConditionReport: clamp и recommendConservationHours с/без трещин
        ConditionReport crHigh("CR-H", "A-1", "Dr. Fox", 120.0, false);
        CHECK_EQUAL("A-1", crHigh.artifactId());
        CHECK_EQUAL("Dr. Fox", crHigh.inspectorName());
        CHECK_CLOSE(100.0, crHigh.recordedCondition(), 0.01);
        CHECK_CLOSE(0.0, crHigh.recommendConservationHours(), 0.01);

        ConditionReport crCrack("CR-C", "A-2", "Dr. Fox", 50.0, true);
        CHECK_CLOSE(60.0, crCrack.recommendConservationHours(), 0.01); // 50*0.8 + 20 = 60

        ConditionReport crClean("CR-N", "A-3", "Dr. Fox", -10.0, false);
        CHECK_CLOSE(0.0, crClean.recordedCondition(), 0.01);
        CHECK_CLOSE(80.0, crClean.recommendConservationHours(), 0.01); // 100*0.8 = 80

        // RestorationTask: estimateRemainingWorkHours, атомарность executeTask, повторы
        HistoricalEra era("Renaissance", 1400, 1600, "Italy");
        Artifact masterpiece("MP-1", "Masterpiece", 1510, 500000.0, 30.0, Dimensions(50, 70, 5, 6), era);
        Artifact otherArt("MP-2", "Other", 1510, 10000.0, 60.0, Dimensions(20, 20, 5, 2), era);
        Restorer junior("R-JUN", "Junior", 1200.0, 1, "Paint", 2);
        Restorer master("R-MST", "Master", 2500.0, 12, "Paint", 5);

        RestorationTask task("TSK-1", "MP-1", "R-JUN", 90.0, 1500.0);
        CHECK_EQUAL("TSK-1", task.taskId());
        CHECK_EQUAL("MP-1", task.artifactId());
        CHECK_EQUAL("R-JUN", task.assignedRestorerId());
        CHECK_CLOSE(90.0, task.targetCondition(), 0.01);
        CHECK_CLOSE(1500.0, task.estimatedCost(), 0.01);

        // estimateRemainingWorkHours: ID mismatch, критический (<40% -> *1.25), обычный, deficit <= 0
        CHECK_THROW(task.estimateRemainingWorkHours(otherArt), InvalidArtifactDataException);
        CHECK_CLOSE(60.0, task.estimateRemainingWorkHours(masterpiece), 0.01); // (90-30)*0.8*1.25 = 60
        masterpiece.repairCondition(20.0);                                     // теперь 50% (не критический)
        CHECK_CLOSE(32.0, task.estimateRemainingWorkHours(masterpiece), 0.01); // (90-50)*0.8 = 32
        masterpiece.repairCondition(45.0);                                     // 95% >= 90%
        CHECK_CLOSE(0.0, task.estimateRemainingWorkHours(masterpiece), 0.01);
        masterpiece.degradeCondition(65.0); // обратно 30%

        // Атомарность executeTask: при ошибках материал НЕ списывается!
        CHECK_THROW(task.executeTask(otherArt, junior, mat, 20.0), InvalidArtifactDataException);
        CHECK_CLOSE(100.0, mat.quantityGrams(), 0.01);

        CHECK_THROW(task.executeTask(masterpiece, master, mat, 20.0), StaffNotAvailableException); // другой ID мастера
        CHECK_CLOSE(100.0, mat.quantityGrams(), 0.01);

        CHECK_THROW(task.executeTask(masterpiece, junior, mat, 20.0), StaffNotAvailableException); // junior вне смены
        CHECK_CLOSE(100.0, mat.quantityGrams(), 0.01);

        junior.startShift();
        CHECK_THROW(task.executeTask(masterpiece, junior, mat, 20.0), StaffNotAvailableException); // нет квалификации!
        CHECK_CLOSE(100.0, mat.quantityGrams(), 0.01); // критическая проверка атомарности!

        // Корректное выполнение и повторное выполнение
        RestorationTask masterTask("TSK-2", "MP-1", "R-MST", 90.0, 1500.0);
        master.startShift();
        CHECK_THROW(masterTask.executeTask(masterpiece, master, mat, 500.0), InsufficientFundsException);
        CHECK(!masterTask.isCompleted());
        masterTask.executeTask(masterpiece, master, mat, 25.0);
        CHECK(masterTask.isCompleted());
        CHECK_CLOSE(75.0, mat.quantityGrams(), 0.01);
        CHECK_CLOSE(90.0, masterpiece.conditionPercent(), 0.01);
        CHECK_CLOSE(0.0, masterTask.estimateRemainingWorkHours(masterpiece), 0.01);
        CHECK_THROW(masterTask.executeTask(masterpiece, master, mat, 10.0), InvalidArtifactDataException);

        // RestorationWorkshop: дубликат активной задачи, повторное завершение, повторный приём после завершения
        RestorationWorkshop ws("Lab-2", 0, 10000.0); // clamp maxConcurrentTasks -> 1
        ws.acceptForRestoration(masterpiece, master);
        CHECK_THROW(ws.acceptForRestoration(masterpiece, master), InvalidArtifactDataException); // дубликат активной
        ws.completeTaskById("TASK-MP-1", masterpiece, master, mat);
        CHECK_THROW(ws.completeTaskById("TASK-MP-1", masterpiece, master, mat), ArtifactNotFoundException); // повтор
        // После завершения предыдущего наряда повторная приёмка того же экспоната разрешена
        ws.acceptForRestoration(masterpiece, master);
        CHECK_EQUAL(1, ws.countPendingTasks());
        CHECK_EQUAL(std::size_t{2}, ws.totalTasks());

        // Два параллельных наряда на разные экспонаты в мастерской на 2 места
        RestorationWorkshop multiLab("Multi Lab", 2, 15000.0);
        multiLab.acceptForRestoration(masterpiece, master);
        multiLab.acceptForRestoration(otherArt, master);
        CHECK_EQUAL(2, multiLab.countPendingTasks());
        multiLab.completeTaskById("TASK-MP-2", otherArt, master, mat);
        CHECK_EQUAL(1, multiLab.countPendingTasks());
    }

    // 47. SecuritySystem: камеры, сигнализация, пропуски, пульт
    TEST(SecuritySystemDeepBranches) {
        CHECK_THROW(SecurityCamera("CAM-B", 0, true), InvalidArtifactDataException);
        SecurityCamera cam("CAM-10", 3, false);
        CHECK_EQUAL(3, cam.hallNumber());
        CHECK(!cam.hasNightVision());
        cam.recordFootage(0.0);
        cam.recordFootage(-2.0);
        CHECK_CLOSE(0.0, cam.storageUsedGb(), 0.01);
        cam.stopRecording();
        CHECK(!cam.isRecording());
        cam.recordFootage(10.0); // остановлена -> не пишет
        CHECK_CLOSE(0.0, cam.storageUsedGb(), 0.01);

        CHECK_THROW(AlarmTrigger("ALM-B", 0), InvalidArtifactDataException);
        AlarmTrigger trig("ALM-10", 3);
        CHECK_EQUAL(3, trig.zoneHallNumber());
        SecurityGuard offGuard("G-OFF", "Off", 1200.0, 2, "L-1", true);
        SecurityGuard noRadioGuard("G-NR", "NoRadio", 1200.0, 2, "L-2", false);
        SecurityGuard onGuard("G-ON", "On", 1200.0, 2, "L-3", true);
        noRadioGuard.startShift();
        onGuard.startShift();

        // Снятие с охраны вне смены запрещено; со сменой — снимает
        CHECK_THROW(trig.disarmTrigger(offGuard), StaffNotAvailableException);
        trig.disarmTrigger(onGuard);
        CHECK(!trig.isArmed());
        // tripAlarm() на снятом -> SecurityBreachException
        CHECK_THROW(trig.tripAlarm(), SecurityBreachException);
        CHECK(!trig.isTripped());

        // Постановка на охрану -> tripAlarm() -> resetAlarm без смены/без рации/со сменой
        trig.armTrigger();
        trig.tripAlarm();
        CHECK(trig.isTripped());
        CHECK_THROW(trig.resetAlarm(offGuard), StaffNotAvailableException);
        CHECK_THROW(trig.resetAlarm(noRadioGuard), StaffNotAvailableException);
        CHECK(trig.isTripped());
        trig.resetAlarm(onGuard);
        CHECK(!trig.isTripped());
        CHECK_EQUAL(1, onGuard.resolvedIncidentsCount());

        // AccessBadge: все 3 исхода canAccessVault, успешный upgradeClearance и границы
        StorageVault vault("V-SEC", 10, 3);
        AccessBadge badge("BDG-10", "E-1", -2); // clamp -> 1
        CHECK_EQUAL(1, badge.clearanceLevel());
        CHECK(!badge.canAccessVault(vault)); // активный, но уровень < 3
        badge.upgradeClearance(4);
        CHECK_EQUAL(4, badge.clearanceLevel());
        CHECK(badge.canAccessVault(vault)); // активный и уровень >= 3
        badge.upgradeClearance(2);          // не понижается ниже текущего
        CHECK_EQUAL(4, badge.clearanceLevel());
        badge.upgradeClearance(10); // clamp -> 5
        CHECK_EQUAL(5, badge.clearanceLevel());
        badge.revokeBadge();
        CHECK(!badge.canAccessVault(vault)); // уровень 5, но отозван

        // SecurityControlCenter: дубликаты камер/датчиков, liftLockdown без смены и со сменой
        SecurityControlCenter center("HQ-2");
        SecurityCamera cam2("CAM-11", 4, true);
        AlarmTrigger trig2("ALM-11", 4);
        center.registerCamera(cam);
        center.registerCamera(cam2);
        CHECK_THROW(center.registerCamera(cam), InvalidArtifactDataException);
        center.registerAlarm(trig);
        center.registerAlarm(trig2);
        CHECK_THROW(center.registerAlarm(trig), InvalidArtifactDataException);

        ExhibitionHall hall(3, "Gallery 3", 1, 100.0, 20, 500.0);
        center.triggerEmergencyLockdown(hall);
        CHECK_THROW(center.liftLockdown(offGuard), StaffNotAvailableException);
        CHECK(center.isLockdownActive());
        center.liftLockdown(onGuard);
        CHECK(!center.isLockdownActive());
    }

    // 48. MuseumBudget и TicketOffice: отсутствие двойного учёта, атомарность и смешанный возврат
    TEST(MuseumBudgetAndTicketOfficeAccountingAtomicity) {
        MuseumBudget budget(2026, -50.0, -20.0);
        CHECK_CLOSE(0.0, budget.currentBalance(), 0.01);
        budget.receiveIncome(0.0);
        budget.receiveIncome(-10.0);
        CHECK_CLOSE(0.0, budget.currentBalance(), 0.01);
        CHECK_THROW(budget.allocateExpense(-5.0), InsufficientFundsException);

        MuseumBudget activeBudget(2026, 100.0, 50.0);
        CHECK(!activeBudget.isSubsidyApplied());
        activeBudget.applyStateSubsidy();
        CHECK(activeBudget.isSubsidyApplied());
        CHECK_CLOSE(150.0, activeBudget.currentBalance(), 0.01);
        CHECK_THROW(activeBudget.applyStateSubsidy(), InvalidArtifactDataException);

        HistoricalEra era("Modern", 1900, 2000, "EU");
        Artifact art("TO-A1", "Painting", 1930, 5000.0, 90.0, Dimensions(20, 20, 5, 2), era);
        ExhibitionHall hall(1, "Hall 1", 1, 100.0, 2, 500.0);
        Exhibition tempExh("EX-TMP", "Guest Show", "Art", 20.0, true); // цена = 20 * 1.25 = 25.0
        tempExh.addExhibit(art, hall);
        tempExh.openExhibition();

        TicketOffice office("BOX-2");
        Visitor richCash("V-1", "Cash Guest", 30, false, 100.0, false);
        Visitor richCard("V-2", "Card Guest", 30, false, 100.0, false);
        Visitor poorGuest("V-3", "Poor Guest", 30, false, 10.0, false);

        // 1) Атомарность при InsufficientFundsException: посетитель НЕ остаётся в зале!
        CHECK_THROW(office.sellTicket(poorGuest, tempExh, hall, activeBudget, false), InsufficientFundsException);
        CHECK_EQUAL(0, hall.currentVisitors());
        CHECK_EQUAL(0, office.soldTicketsCount());
        CHECK_CLOSE(0.0, office.cashInRegister(), 0.01);
        CHECK_CLOSE(150.0, activeBudget.currentBalance(), 0.01);

        // 2) Оплата наличными (payByCard=false): пополняется ТОЛЬКО касса, бюджет НЕ меняется!
        Ticket cashTicket = office.sellTicket(richCash, tempExh, hall, activeBudget, false);
        CHECK_CLOSE(25.0, cashTicket.finalPrice(), 0.01);
        CHECK_CLOSE(25.0, office.cashInRegister(), 0.01);
        CHECK_CLOSE(150.0, activeBudget.currentBalance(), 0.01); // нет двойного учёта!
        CHECK_CLOSE(75.0, richCash.walletBalance(), 0.01);

        // Инкассация переводит кассу в бюджет ровно один раз
        office.transferCashToBudget(activeBudget);
        CHECK_CLOSE(0.0, office.cashInRegister(), 0.01);
        CHECK_CLOSE(175.0, activeBudget.currentBalance(), 0.01);
        office.transferCashToBudget(activeBudget); // повторная на пустой кассе — no-op
        CHECK_CLOSE(175.0, activeBudget.currentBalance(), 0.01);

        // 3) Оплата картой (payByCard=true): пополняется ТОЛЬКО бюджет, касса остаётся 0!
        Ticket cardTicket = office.sellTicket(richCard, tempExh, hall, activeBudget, true);
        CHECK_CLOSE(0.0, office.cashInRegister(), 0.01);
        CHECK_CLOSE(200.0, activeBudget.currentBalance(), 0.01);

        // 4) Зал переполнен (2/2) -> HallOvercapacityException, баланс посетителя не тронут
        Visitor extra("V-4", "Late Guest", 30, false, 100.0, false);
        CHECK_THROW(office.sellTicket(extra, tempExh, hall, activeBudget, false), HallOvercapacityException);
        CHECK_CLOSE(100.0, extra.walletBalance(), 0.01);

        // 5) Атомарность processTicketRefund: чужой посетитель / использованный билет не списывают бюджет
        CHECK_THROW(office.processTicketRefund(cardTicket, richCash, activeBudget), InvalidTicketException);
        CHECK_CLOSE(200.0, activeBudget.currentBalance(), 0.01);

        // 6) Возврат ЧАСТИЧНО из кассы и ЧАСТИЧНО из бюджета:
        // Продадим билет со скидкой 60% (или ребёнку со скидкой 50%: 25 * 0.5 = 12.5) за наличные в кассу
        hall.evacuateVisitors();
        Visitor kid("V-K", "Kid", 10, false, 50.0, false);
        Ticket kidTicket = office.sellTicket(kid, tempExh, hall, activeBudget, false);
        CHECK_CLOSE(12.5, kidTicket.finalPrice(), 0.01);
        CHECK_CLOSE(12.5, office.cashInRegister(), 0.01);
        // Теперь возвращаем cardTicket (25.0): 12.5 возьмётся из кассы, ещё 12.5 из бюджета (200 -> 187.5)
        office.processTicketRefund(cardTicket, richCard, activeBudget);
        CHECK_CLOSE(0.0, office.cashInRegister(), 0.01);
        CHECK_CLOSE(187.5, activeBudget.currentBalance(), 0.01);
        CHECK_CLOSE(100.0, richCard.walletBalance(), 0.01);
        CHECK(cardTicket.isRefunded());
        // Повторный возврат бросает InvalidTicketException без списания бюджета
        CHECK_THROW(office.processTicketRefund(cardTicket, richCard, activeBudget), InvalidTicketException);
        CHECK_CLOSE(187.5, activeBudget.currentBalance(), 0.01);

        // 7) Возврат при нехватке бюджета (атомарность: билет не помечен возвращённым)
        MuseumBudget emptyBudget(2026, 0.0, 0.0);
        CHECK_THROW(office.processTicketRefund(cashTicket, richCash, emptyBudget), InsufficientFundsException);
        CHECK(!cashTicket.isRefunded());
        CHECK_CLOSE(75.0, richCash.walletBalance(), 0.01);

        // 8) Бесплатная выставка (finalPrice == 0)
        Exhibition freeExh("EX-FREE", "Open Day", "Public", 0.0, false);
        freeExh.addExhibit(art, hall);
        freeExh.openExhibition();
        Ticket freeTck = office.sellTicket(poorGuest, freeExh, hall, activeBudget, false);
        CHECK_CLOSE(0.0, freeTck.finalPrice(), 0.01);
        CHECK_CLOSE(10.0, poorGuest.walletBalance(), 0.01);
    }

    // 49. DonationGrant, SouvenirItem и GiftShop: скидки, атомарность и дубликаты
    TEST(DonationGrantSouvenirAndGiftShopDeep) {
        RestorationTask task("RT-1", "A-1", "E-1", 95.0, 2000.0);
        DonationGrant smallGrant("DG-1", "Donor", 1500.0, "Art");
        DonationGrant bigGrant("DG-2", "Patron", 15000.0, "Restoration");
        DonationGrant negGrant("DG-3", "Neg", -100.0, "Test");
        CHECK_CLOSE(0.0, negGrant.amount(), 0.01);
        CHECK(!smallGrant.isLargePatron());
        CHECK(!smallGrant.canFundRestoration(task));
        CHECK(bigGrant.isLargePatron());
        CHECK(bigGrant.canFundRestoration(task));
        CHECK_CLOSE(15000.0, bigGrant.amount(), 0.01);

        // SouvenirItem: clamp, неактивная карта, sellUnits/restockUnits <= 0
        SouvenirItem item("SKU-10", "Art Album", 40.0, 5);
        CHECK_EQUAL("SKU-10", item.skuCode());
        CHECK_EQUAL("Art Album", item.itemName());
        CHECK_CLOSE(40.0, item.unitPrice(), 0.01);
        CHECK_THROW(item.sellUnits(0), TicketSoldOutException);
        CHECK_THROW(item.sellUnits(-2), TicketSoldOutException);
        item.restockUnits(0);
        item.restockUnits(-3);
        CHECK_EQUAL(5, item.stockQuantity());

        MembershipCard inactiveCard("MC-OFF", "V-1", "Platinum", 2000);
        inactiveCard.deactivateCard();
        CHECK_CLOSE(40.0, item.applyMemberDiscountPrice(inactiveCard), 0.01); // неактивная -> без скидки

        SouvenirItem negItem("SKU-NEG", "Freebie", -10.0, -5);
        CHECK_CLOSE(0.0, negItem.unitPrice(), 0.01);
        CHECK_EQUAL(0, negItem.stockQuantity());
        negItem.restockUnits(2);

        // GiftShop: дубликат SKU, скидка по карте, атомарность при ошибках, бесплатный товар
        GiftShop shop("Gallery Shop");
        shop.addSouvenirItem(item);
        shop.addSouvenirItem(negItem);
        CHECK_THROW(shop.addSouvenirItem(item), InvalidArtifactDataException); // дубликат SKU

        MuseumBudget budget(2026, 500.0, 0.0);
        Visitor buyer("V-B", "Buyer", 30, false, 70.0);
        MembershipCard goldCard("MC-G", "V-B", "Gold", 600);

        CHECK_THROW(shop.purchaseSouvenir(buyer, "SKU-10", 0, budget), InvalidArtifactDataException);
        // Нехватка товара на складе -> атомарность
        CHECK_THROW(shop.purchaseSouvenir(buyer, "SKU-10", 10, budget), TicketSoldOutException);
        CHECK_CLOSE(70.0, buyer.walletBalance(), 0.01);
        CHECK_CLOSE(500.0, budget.currentBalance(), 0.01);
        CHECK_EQUAL(0, shop.transactionsCount());

        // Нехватка средств у посетителя (2 * 40 = 80 > 70) -> атомарность
        CHECK_THROW(shop.purchaseSouvenir(buyer, "SKU-10", 2, budget), InsufficientFundsException);
        CHECK_CLOSE(70.0, buyer.walletBalance(), 0.01);
        CHECK_CLOSE(200.0, shop.calculateInventoryValue(), 0.01); // остаток 5 шт. не списался!

        // Покупка 2 шт. со скидкой Gold (-15%: 2 * 34 = 68 <= 70) -> успех!
        double paid = shop.purchaseSouvenir(buyer, "SKU-10", 2, budget, &goldCard);
        CHECK_CLOSE(68.0, paid, 0.01);
        CHECK_CLOSE(2.0, buyer.walletBalance(), 0.01);
        CHECK_CLOSE(568.0, budget.currentBalance(), 0.01);
        CHECK_CLOSE(68.0, shop.dailySales(), 0.01);
        CHECK_EQUAL(1, shop.transactionsCount());

        // Бесплатный сувенир (totalCost == 0)
        double freePaid = shop.purchaseSouvenir(buyer, "SKU-NEG", 1, budget);
        CHECK_CLOSE(0.0, freePaid, 0.01);
        CHECK_EQUAL(2, shop.transactionsCount());
    }

    // 50. Museum Facade: дубликат зала, несуществующий зал, откат vault_, нехватка ФОТ, const-геттеры
    TEST(MuseumFacadeEdgeCasesRollbackAndConstGetters) {
        Museum museum("National Museum", 1920, "Minsk");
        ExhibitionHall hall1(1, "Hall 1", 1, 200.0, 40, 500.0);
        ExhibitionHall hall2(2, "Hall 2", 1, 150.0, 30, 500.0);
        museum.addExhibitionHall(hall1);
        museum.addExhibitionHall(hall2);
        CHECK_THROW(museum.addExhibitionHall(hall1), InvalidArtifactDataException); // дубликат зала
        CHECK_EQUAL(70, museum.calculateTotalVisitorCapacity());

        HistoricalEra era("Modern", 1800, 1950, "Europe");
        Artifact art1("MS-A1", "Painting", 1900, 20000.0, 85.0, Dimensions(40, 50, 5, 4), era);
        CHECK_THROW(museum.acquireNewArtifact(art1, 99, "No such hall"), InvalidArtifactDataException);

        // Проверка отката vault_ и isOnDisplay при дубликате в каталоге
        museum.catalog().registerArtifact(art1, 1, "Pre-registered");
        art1.setOnDisplay(true);
        CHECK_THROW(museum.acquireNewArtifact(art1, 1, "Duplicate in catalog"), InvalidArtifactDataException);
        CHECK(!museum.vault().containsArtifact("MS-A1")); // откатился из хранилища!
        CHECK(art1.isOnDisplay());                        // флаг isOnDisplay восстановлен!

        // Проверка const-геттеров Museum
        const Museum& cm = museum;
        CHECK_EQUAL("National Museum", cm.museumName());
        CHECK_EQUAL(1920, cm.foundedYear());
        CHECK_EQUAL("Minsk", cm.city());
        CHECK_EQUAL(std::size_t{1}, cm.catalog().totalEntries());
        CHECK_EQUAL(std::size_t{0}, cm.vault().storedCount());
        CHECK_CLOSE(150000.0, cm.budget().currentBalance(), 0.01);
        CHECK_EQUAL(std::size_t{0}, cm.hrDepartment().staffCount());
        CHECK(!cm.securityCenter().isLockdownActive());
        CHECK_EQUAL(std::size_t{2}, cm.halls().size());
        CHECK(!museum.securityCenter().isLockdownActive());

        // Нехватка бюджета на выплату зарплаты
        Employee expensive("E-EXP", "Director", "Director", 50000.0, 20); // 50000 * 1.6 = 80000
        museum.hrDepartment().hireEmployee(expensive);
        museum.budget().allocateExpense(100000.0); // остаток 50000 < 80000
        CHECK_THROW(museum.payMonthlyStaffSalaries(), InsufficientFundsException);
        CHECK_CLOSE(50000.0, museum.budget().currentBalance(), 0.01);
    }

} // SUITE(MuseumDomainTests)

int main(int, const char*[]) {
    return UnitTest::RunAllTests();
}

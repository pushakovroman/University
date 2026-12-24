/**
 * @file HallsAndClimate.cpp
 * @author Roman Pushakov (Лабораторная работа №2, ППОИС)
 * @brief Реализация классов залов, витрин, освещения, микроклимата и фондохранилища.
 */

#include "HallsAndClimate.h"

#include <algorithm>
#include <utility>

namespace {
constexpr double kDefaultTempC = 20.0;
constexpr double kDefaultHumidity = 45.0;
constexpr double kDefaultLux = 120.0;
constexpr double kMinHumidityPercent = 0.0;
constexpr double kMaxHumidityPercent = 100.0;
constexpr double kMinManuscriptHumidityPercent = 30.0;
constexpr double kGlassLightBonusFactor = 1.25;
constexpr double kWattsPerLampAtFull = 18.0;
constexpr int kNightModeDimmingPercent = 15;
constexpr double kFullLuxAt100Percent = 200.0;
constexpr int kMinSecurityLevel = 1;
constexpr int kMaxSecurityLevel = 5;
} // namespace

ClimateSensor::ClimateSensor(const std::string& sensorId,
                             double temperatureCelsius,
                             double humidityPercent,
                             double lightLux)
    : sensorId_(sensorId),
      temperatureCelsius_(temperatureCelsius),
      humidityPercent_(humidityPercent),
      lightLux_(lightLux),
      isOnline_(true) {
    if (sensorId.empty()) {
        throw InvalidArtifactDataException("Climate sensor ID cannot be empty");
    }
    if (humidityPercent < kMinHumidityPercent || humidityPercent > kMaxHumidityPercent || lightLux < 0.0) {
        throw InvalidArtifactDataException("Climate sensor readings are out of physical range");
    }
}

void ClimateSensor::updateReadings(double tempC, double humidity, double lux) {
    if (humidity < kMinHumidityPercent || humidity > kMaxHumidityPercent || lux < 0.0) {
        throw InvalidArtifactDataException("Climate sensor readings are out of physical range");
    }
    temperatureCelsius_ = tempC;
    humidityPercent_ = humidity;
    lightLux_ = lux;
    isOnline_ = true;
}

bool ClimateSensor::isWithinNorms(double minTemp, double maxTemp, double maxHumidity, double maxLux) const {
    if (minTemp > maxTemp ||
        maxHumidity < kMinHumidityPercent || maxHumidity > kMaxHumidityPercent ||
        maxLux < 0.0) {
        throw InvalidArtifactDataException("Invalid climate norm boundaries");
    }
    return isOnline_ &&
           temperatureCelsius_ >= minTemp &&
           temperatureCelsius_ <= maxTemp &&
           humidityPercent_ <= maxHumidity &&
           lightLux_ <= maxLux;
}

void ClimateSensor::calibrateSensor() {
    temperatureCelsius_ = kDefaultTempC;
    humidityPercent_ = kDefaultHumidity;
    lightLux_ = kDefaultLux;
    isOnline_ = true;
}

void ClimateSensor::disconnectSensor() {
    isOnline_ = false;
}

ClimateControlUnit::ClimateControlUnit(const std::string& unitId,
                                       double targetTempCelsius,
                                       double targetHumidityPercent,
                                       double maxLightLux)
    : unitId_(unitId),
      targetTempCelsius_(targetTempCelsius),
      targetHumidityPercent_(targetHumidityPercent),
      maxLightLux_(maxLightLux),
      isActive_(true) {
    if (unitId.empty() ||
        targetHumidityPercent < kMinHumidityPercent || targetHumidityPercent > kMaxHumidityPercent ||
        maxLightLux <= 0.0) {
        throw InvalidArtifactDataException("Invalid climate control unit configuration");
    }
}

void ClimateControlUnit::adjustToSensor(ClimateSensor& sensor) {
    isActive_ = true;
    sensor.updateReadings(targetTempCelsius_, targetHumidityPercent_, maxLightLux_ * 0.8);
}

void ClimateControlUnit::verifyArtifactSafety(const AncientManuscript& manuscript,
                                              const ClimateSensor& sensor) const {
    if (!manuscript.isHumiditySafe(sensor.humidityPercent())) {
        double allowedLimit = (sensor.humidityPercent() < kMinManuscriptHumidityPercent)
                                  ? kMinManuscriptHumidityPercent
                                  : manuscript.maxHumidityPercent();
        throw ClimateOutOfRangeException("Humidity", sensor.humidityPercent(), allowedLimit);
    }
}

void ClimateControlUnit::verifyPaintingLight(const Painting& painting, const ClimateSensor& sensor) const {
    if (!painting.isLightSafe(sensor.lightLux())) {
        double effectiveLimit = painting.hasProtectiveGlass()
                                    ? painting.maxLightLux() * kGlassLightBonusFactor
                                    : painting.maxLightLux();
        throw ClimateOutOfRangeException("LightLux", sensor.lightLux(), effectiveLimit);
    }
}

DisplayCase::DisplayCase(const std::string& caseId,
                         const Dimensions& maxDimensions,
                         bool hasAlarm,
                         bool isHermetic)
    : caseId_(caseId),
      maxDimensions_(maxDimensions),
      hasAlarm_(hasAlarm),
      isHermetic_(isHermetic),
      isLocked_(false),
      placedArtifact_(nullptr) {
    if (caseId.empty()) {
        throw InvalidArtifactDataException("Display case ID cannot be empty");
    }
}

DisplayCase::~DisplayCase() {
    if (placedArtifact_ != nullptr) {
        placedArtifact_->setOnDisplay(false);
        placedArtifact_ = nullptr;
    }
}

DisplayCase::DisplayCase(DisplayCase&& other) noexcept
    : caseId_(std::move(other.caseId_)),
      maxDimensions_(other.maxDimensions_),
      hasAlarm_(other.hasAlarm_),
      isHermetic_(other.isHermetic_),
      isLocked_(other.isLocked_),
      placedArtifact_(other.placedArtifact_) {
    other.placedArtifact_ = nullptr;
    other.isLocked_ = false;
}

DisplayCase& DisplayCase::operator=(DisplayCase&& other) noexcept {
    if (this != &other) {
        if (placedArtifact_ != nullptr) {
            placedArtifact_->setOnDisplay(false);
        }
        caseId_ = std::move(other.caseId_);
        maxDimensions_ = other.maxDimensions_;
        hasAlarm_ = other.hasAlarm_;
        isHermetic_ = other.isHermetic_;
        isLocked_ = other.isLocked_;
        placedArtifact_ = other.placedArtifact_;
        other.placedArtifact_ = nullptr;
        other.isLocked_ = false;
    }
    return *this;
}

void DisplayCase::mountArtifact(Artifact& artifact) {
    if (isLocked_) {
        throw SecurityBreachException("DisplayCase " + caseId_ + " is locked");
    }
    if (placedArtifact_ != nullptr) {
        throw HallOvercapacityException("DisplayCase " + caseId_, 1);
    }
    if (artifact.needsRestoration()) {
        throw RestorationRequiredException(artifact.title(), artifact.conditionPercent());
    }
    if (!artifact.dimensions().fitsWithin(maxDimensions_)) {
        throw InvalidArtifactDataException("Artifact exceeds display case dimensions");
    }
    placedArtifact_ = &artifact;
    artifact.setOnDisplay(true);
}

void DisplayCase::unmountArtifact() {
    if (isLocked_) {
        throw SecurityBreachException("DisplayCase " + caseId_ + " is locked");
    }
    if (placedArtifact_ != nullptr) {
        placedArtifact_->setOnDisplay(false);
        placedArtifact_ = nullptr;
    }
}

void DisplayCase::lockCase() {
    isLocked_ = true;
}

void DisplayCase::unlockCase() {
    isLocked_ = false;
}

bool DisplayCase::isSuitableForFragile() const {
    return hasAlarm_ && isHermetic_;
}

LightingSystem::LightingSystem(const std::string& systemId,
                               int lampCount,
                               double currentLux,
                               int dimmingPercent)
    : systemId_(systemId),
      lampCount_(lampCount),
      currentLux_(currentLux),
      maxLux_(kFullLuxAt100Percent),
      dimmingPercent_(dimmingPercent) {
    if (systemId.empty()) {
        throw InvalidArtifactDataException("Lighting system ID cannot be empty");
    }
    if (lampCount <= 0) {
        throw InvalidArtifactDataException("Lamp count must be positive");
    }
    if (currentLux < 0.0) {
        throw InvalidArtifactDataException("Current lux cannot be negative");
    }
    if (dimmingPercent < 0 || dimmingPercent > 100) {
        throw InvalidArtifactDataException("Dimming percent must be in range [0, 100]");
    }
    if (dimmingPercent_ > 0 && currentLux_ > 0.0) {
        maxLux_ = currentLux_ * (100.0 / static_cast<double>(dimmingPercent_));
    } else {
        maxLux_ = (currentLux_ > 0.0) ? currentLux_ : kFullLuxAt100Percent;
        if (dimmingPercent_ == 0) {
            currentLux_ = 0.0;
        }
    }
}

void LightingSystem::setDimming(int percent) {
    dimmingPercent_ = std::clamp(percent, 0, 100);
    currentLux_ = maxLux_ * (static_cast<double>(dimmingPercent_) / 100.0);
}

double LightingSystem::calculatePowerConsumptionWatts() const {
    return static_cast<double>(lampCount_) * kWattsPerLampAtFull * (static_cast<double>(dimmingPercent_) / 100.0);
}

void LightingSystem::activateNightMode() {
    setDimming(kNightModeDimmingPercent);
}

ExhibitionHall::ExhibitionHall(int hallNumber,
                               const std::string& hallName,
                               int floorNumber,
                               double areaSqMeters,
                               int maxVisitors,
                               double maxFloorLoadKgPerSqM)
    : hallNumber_(hallNumber),
      hallName_(hallName),
      floorNumber_(floorNumber),
      areaSqMeters_(areaSqMeters),
      maxVisitors_(maxVisitors),
      currentVisitors_(0),
      maxFloorLoadKgPerSqM_(maxFloorLoadKgPerSqM) {
    if (hallNumber <= 0 || hallName.empty() || areaSqMeters <= 0.0 ||
        maxVisitors < 0 || maxFloorLoadKgPerSqM <= 0.0) {
        throw InvalidArtifactDataException("Invalid exhibition hall parameters");
    }
}

void ExhibitionHall::admitVisitors(int count) {
    if (count < 0 || currentVisitors_ + count > maxVisitors_) {
        throw HallOvercapacityException(hallName_, maxVisitors_);
    }
    currentVisitors_ += count;
}

void ExhibitionHall::evacuateVisitors() {
    currentVisitors_ = 0;
}

bool ExhibitionHall::canAccommodateSculpture(const Sculpture& sculpture) const {
    return sculpture.verifyFloorCapacity(maxFloorLoadKgPerSqM_);
}

double ExhibitionHall::calculateOccupancyPercent() const {
    if (maxVisitors_ <= 0) {
        return 0.0;
    }
    return (static_cast<double>(currentVisitors_) / static_cast<double>(maxVisitors_)) * 100.0;
}

StorageVault::StorageVault(const std::string& vaultId,
                           int maxCapacity,
                           int securityLevel,
                           const ClimateControlUnit& climateUnit)
    : vaultId_(vaultId),
      maxCapacity_(maxCapacity),
      securityLevel_(securityLevel),
      climateUnit_(climateUnit),
      storedArtifacts_() {
    if (vaultId.empty() || maxCapacity <= 0 ||
        securityLevel < kMinSecurityLevel || securityLevel > kMaxSecurityLevel) {
        throw InvalidArtifactDataException("Invalid storage vault configuration");
    }
}

void StorageVault::depositArtifact(Artifact& artifact) {
    if (static_cast<int>(storedArtifacts_.size()) >= maxCapacity_) {
        throw HallOvercapacityException(vaultId_, maxCapacity_);
    }
    if (containsArtifact(artifact.inventoryNumber())) {
        throw InvalidArtifactDataException("Artifact already stored in vault: " + artifact.inventoryNumber());
    }
    artifact.setOnDisplay(false);
    storedArtifacts_.push_back(&artifact);
}

Artifact* StorageVault::withdrawArtifact(const std::string& inventoryNumber) {
    for (auto it = storedArtifacts_.begin(); it != storedArtifacts_.end(); ++it) {
        if ((*it)->inventoryNumber() == inventoryNumber) {
            Artifact* found = *it;
            storedArtifacts_.erase(it);
            return found;
        }
    }
    throw ArtifactNotFoundException(inventoryNumber);
}

bool StorageVault::containsArtifact(const std::string& inventoryNumber) const {
    for (const Artifact* item : storedArtifacts_) {
        if (item->inventoryNumber() == inventoryNumber) {
            return true;
        }
    }
    return false;
}

double StorageVault::calculateTotalStoredValue() const {
    double sum = 0.0;
    for (const Artifact* item : storedArtifacts_) {
        sum += item->estimatedValue();
    }
    return sum;
}

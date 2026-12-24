/**
 * @file CargoAndCustoms.cpp
 * @brief Реализация классов габаритов, категорий грузов и таможенного оформления.
 */

#include "CargoAndCustoms.h"

#include <algorithm>
#include <cmath>

// ============================================================================
// CargoDimensions
// ============================================================================

CargoDimensions::CargoDimensions(double lengthCm,
                                 double widthCm,
                                 double heightCm,
                                 double weightKg)
    : lengthCm_(lengthCm),
      widthCm_(widthCm),
      heightCm_(heightCm),
      weightKg_(weightKg) {
    if (!std::isfinite(lengthCm) || lengthCm <= 0.0) {
        throw InvalidLogisticsDataException("Cargo length must be positive", "lengthCm");
    }
    if (!std::isfinite(widthCm) || widthCm <= 0.0) {
        throw InvalidLogisticsDataException("Cargo width must be positive", "widthCm");
    }
    if (!std::isfinite(heightCm) || heightCm <= 0.0) {
        throw InvalidLogisticsDataException("Cargo height must be positive", "heightCm");
    }
    if (!std::isfinite(weightKg) || weightKg <= 0.0) {
        throw InvalidLogisticsDataException("Cargo weight must be positive", "weightKg");
    }
}

double CargoDimensions::calculateVolumeCubicMeters() const {
    return lengthCm_ * widthCm_ * heightCm_ * 1e-6;
}

double CargoDimensions::calculateVolumetricWeightKg() const {
    return (lengthCm_ * widthCm_ * heightCm_) / 5000.0;
}

bool CargoDimensions::fitsInContainer(const CargoDimensions& containerBounds) const {
    return lengthCm_ <= containerBounds.lengthCm_ &&
           widthCm_ <= containerBounds.widthCm_ &&
           heightCm_ <= containerBounds.heightCm_ &&
           weightKg_ <= containerBounds.weightKg_;
}

// ============================================================================
// Cargo
// ============================================================================

Cargo::Cargo(const std::string& cargoId,
             const std::string& description,
             const CargoDimensions& dimensions,
             double declaredValue,
             int priorityLevel,
             bool isInsured)
    : cargoId_(cargoId),
      description_(description),
      dimensions_(dimensions),
      declaredValue_(declaredValue),
      priorityLevel_(priorityLevel),
      isInsured_(isInsured) {
    if (cargoId.empty()) {
        throw InvalidLogisticsDataException("Cargo ID cannot be empty", "cargoId");
    }
    if (description.empty()) {
        throw InvalidLogisticsDataException("Cargo description cannot be empty", "description");
    }
    if (!std::isfinite(declaredValue) || declaredValue < 0.0) {
        throw InvalidLogisticsDataException("Declared value cannot be negative", "declaredValue");
    }
    if (priorityLevel < 1 || priorityLevel > 5) {
        throw InvalidLogisticsDataException("Priority level must be within [1, 5]", "priorityLevel");
    }
}

double Cargo::calculateHandlingFee() const {
    return 25.0 + dimensions_.weightKg() * 0.4 + declaredValue_ * 0.002;
}

bool Cargo::requiresSpecialTransport() const {
    return false;
}

double Cargo::assessRiskScore() const {
    const double weightRisk = std::min(30.0, dimensions_.weightKg() * 0.005);
    const double valueRisk = std::min(35.0, declaredValue_ * 0.0005);
    const double priorityRisk = static_cast<double>(priorityLevel_) * 5.0;
    double score = 10.0 + weightRisk + valueRisk + priorityRisk;
    if (isInsured_) {
        score *= 0.70;
    }
    return std::clamp(score, 0.0, 100.0);
}

void Cargo::markInsured() {
    isInsured_ = true;
}

// ============================================================================
// FragileCargo
// ============================================================================

FragileCargo::FragileCargo(const std::string& cargoId,
                           const std::string& description,
                           const CargoDimensions& dimensions,
                           double declaredValue,
                           double maxGForce,
                           const std::string& packagingType,
                           int fragilityGrade,
                           bool shockSensorInstalled)
    : Cargo(cargoId, description, dimensions, declaredValue, 3, false),
      maxGForce_(maxGForce),
      shockSensorInstalled_(shockSensorInstalled),
      packagingType_(packagingType),
      fragilityGrade_(fragilityGrade) {
    if (!std::isfinite(maxGForce) || maxGForce <= 0.0) {
        throw InvalidLogisticsDataException("Max G-force must be positive", "maxGForce");
    }
    if (packagingType.empty()) {
        throw InvalidLogisticsDataException("Packaging type cannot be empty", "packagingType");
    }
    if (fragilityGrade < 1 || fragilityGrade > 5) {
        throw InvalidLogisticsDataException("Fragility grade must be within [1, 5]", "fragilityGrade");
    }
}

double FragileCargo::calculateHandlingFee() const {
    return Cargo::calculateHandlingFee() +
           static_cast<double>(fragilityGrade_) * 18.0 +
           (shockSensorInstalled_ ? 15.0 : 0.0);
}

bool FragileCargo::requiresSpecialTransport() const {
    return true;
}

bool FragileCargo::verifyPackagingSafety(double expectedVibrationG) const {
    if (!std::isfinite(expectedVibrationG) || expectedVibrationG < 0.0) {
        throw InvalidLogisticsDataException("Expected vibration cannot be negative", "expectedVibrationG");
    }
    const double effectiveMax = shockSensorInstalled_ ? maxGForce_ * 1.15 : maxGForce_;
    return expectedVibrationG <= effectiveMax;
}

void FragileCargo::installShockSensor() {
    shockSensorInstalled_ = true;
}

// ============================================================================
// PerishableCargo
// ============================================================================

PerishableCargo::PerishableCargo(const std::string& cargoId,
                                 const std::string& description,
                                 const CargoDimensions& dimensions,
                                 double declaredValue,
                                 double minTempC,
                                 double maxTempC,
                                 double shelfLifeHours)
    : Cargo(cargoId, description, dimensions, declaredValue, 4, false),
      minTempC_(minTempC),
      maxTempC_(maxTempC),
      shelfLifeHours_(shelfLifeHours),
      elapsedHours_(0.0) {
    if (!std::isfinite(minTempC) || !std::isfinite(maxTempC) || minTempC >= maxTempC) {
        throw InvalidLogisticsDataException("Minimum temperature must be less than maximum temperature", "minTempC");
    }
    if (!std::isfinite(shelfLifeHours) || shelfLifeHours <= 0.0) {
        throw InvalidLogisticsDataException("Shelf life hours must be positive", "shelfLifeHours");
    }
}

double PerishableCargo::calculateHandlingFee() const {
    const double coldChainSurcharge = 65.0 + dimensions().weightKg() * 0.25;
    const double deepFreezeBonus = (minTempC_ < 0.0) ? 25.0 : 0.0;
    return Cargo::calculateHandlingFee() + coldChainSurcharge + deepFreezeBonus;
}

bool PerishableCargo::requiresSpecialTransport() const {
    return true;
}

void PerishableCargo::checkTemperatureCompliance(double actualTempC) const {
    if (!std::isfinite(actualTempC)) {
        throw InvalidLogisticsDataException("Actual temperature must be finite", "actualTempC");
    }
    if (actualTempC < minTempC_ || actualTempC > maxTempC_) {
        throw TemperatureViolationException(actualTempC, minTempC_, maxTempC_);
    }
}

double PerishableCargo::advanceTransitTime(double hoursPassed) {
    if (!std::isfinite(hoursPassed) || hoursPassed <= 0.0) {
        throw InvalidLogisticsDataException("Transit hours passed must be positive", "hoursPassed");
    }
    elapsedHours_ += hoursPassed;
    return std::max(0.0, shelfLifeHours_ - elapsedHours_);
}

// ============================================================================
// HazardousCargo
// ============================================================================

HazardousCargo::HazardousCargo(const std::string& cargoId,
                               const std::string& description,
                               const CargoDimensions& dimensions,
                               double declaredValue,
                               int hazardClass,
                               const std::string& unCode,
                               bool requiresEscort,
                               bool adrCertificateValid)
    : Cargo(cargoId, description, dimensions, declaredValue, 5, false),
      hazardClass_(hazardClass),
      unCode_(unCode),
      requiresEscort_(requiresEscort),
      adrCertificateValid_(adrCertificateValid) {
    if (hazardClass < 1 || hazardClass > 9) {
        throw InvalidLogisticsDataException("Hazard class must be within [1, 9]", "hazardClass");
    }
    if (unCode.empty()) {
        throw InvalidLogisticsDataException("UN code cannot be empty", "unCode");
    }
}

double HazardousCargo::calculateHandlingFee() const {
    const double severitySurcharge = static_cast<double>(10 - hazardClass_) * 25.0;
    const double escortHandling = requiresEscort_ ? 150.0 : 0.0;
    return Cargo::calculateHandlingFee() + 120.0 + severitySurcharge + escortHandling;
}

bool HazardousCargo::requiresSpecialTransport() const {
    return true;
}

void HazardousCargo::validateAdrCompliance() const {
    if (!adrCertificateValid_) {
        throw HazardousMaterialViolationException(
            hazardClass_, "Invalid or expired ADR certificate for cargo UN " + unCode_);
    }
    if (hazardClass_ == 1 && !requiresEscort_) {
        throw HazardousMaterialViolationException(
            hazardClass_, "Hazard class 1 explosive cargo (UN " + unCode_ + ") requires mandatory escort");
    }
}

double HazardousCargo::calculateHazardSurcharge(double distanceKm) const {
    if (!std::isfinite(distanceKm) || distanceKm < 0.0) {
        throw InvalidLogisticsDataException("Distance cannot be negative", "distanceKm");
    }
    const double ratePerKm = 0.45 + static_cast<double>(10 - hazardClass_) * 0.12;
    const double escortCost = requiresEscort_ ? distanceKm * 0.50 : 0.0;
    return distanceKm * ratePerKm + escortCost;
}

// ============================================================================
// ExpressCargo
// ============================================================================

ExpressCargo::ExpressCargo(const std::string& cargoId,
                           const std::string& description,
                           const CargoDimensions& dimensions,
                           double declaredValue,
                           double maxDeliveryHours,
                           const std::string& expressTier,
                           double penaltyPerLateHour,
                           bool guaranteedSlot)
    : Cargo(cargoId, description, dimensions, declaredValue, 5, false),
      maxDeliveryHours_(maxDeliveryHours),
      expressTier_(expressTier),
      guaranteedSlot_(guaranteedSlot),
      penaltyPerLateHour_(penaltyPerLateHour) {
    if (!std::isfinite(maxDeliveryHours) || maxDeliveryHours <= 0.0) {
        throw InvalidLogisticsDataException("Max delivery hours must be positive", "maxDeliveryHours");
    }
    if (expressTier.empty()) {
        throw InvalidLogisticsDataException("Express tier cannot be empty", "expressTier");
    }
    if (!std::isfinite(penaltyPerLateHour) || penaltyPerLateHour < 0.0) {
        throw InvalidLogisticsDataException("Penalty per late hour cannot be negative", "penaltyPerLateHour");
    }
}

double ExpressCargo::calculateHandlingFee() const {
    return Cargo::calculateHandlingFee() * 1.45 + (guaranteedSlot_ ? 40.0 : 15.0);
}

bool ExpressCargo::requiresSpecialTransport() const {
    return true;
}

double ExpressCargo::calculateLatePenalty(double actualDeliveryHours) const {
    if (!std::isfinite(actualDeliveryHours) || actualDeliveryHours < 0.0) {
        throw InvalidLogisticsDataException("Actual delivery hours cannot be negative", "actualDeliveryHours");
    }
    if (actualDeliveryHours <= maxDeliveryHours_) {
        return 0.0;
    }
    return (actualDeliveryHours - maxDeliveryHours_) * penaltyPerLateHour_;
}

bool ExpressCargo::canMeetDeadline(double estimatedTransitHours) const {
    if (!std::isfinite(estimatedTransitHours) || estimatedTransitHours < 0.0) {
        throw InvalidLogisticsDataException("Estimated transit hours cannot be negative", "estimatedTransitHours");
    }
    return estimatedTransitHours <= maxDeliveryHours_;
}

// ============================================================================
// CustomsDeclaration
// ============================================================================

CustomsDeclaration::CustomsDeclaration(const std::string& declarationNumber,
                                       const std::string& cargoId,
                                       const std::string& originCountry,
                                       const std::string& destinationCountry,
                                       const std::string& hsCode,
                                       double dutyRatePercent)
    : declarationNumber_(declarationNumber),
      cargoId_(cargoId),
      originCountry_(originCountry),
      destinationCountry_(destinationCountry),
      hsCode_(hsCode),
      dutyRatePercent_(dutyRatePercent),
      isCleared_(false) {
    if (declarationNumber.empty()) {
        throw InvalidLogisticsDataException("Declaration number cannot be empty", "declarationNumber");
    }
    if (cargoId.empty()) {
        throw InvalidLogisticsDataException("Cargo ID cannot be empty", "cargoId");
    }
    if (originCountry.empty()) {
        throw InvalidLogisticsDataException("Origin country cannot be empty", "originCountry");
    }
    if (destinationCountry.empty()) {
        throw InvalidLogisticsDataException("Destination country cannot be empty", "destinationCountry");
    }
    if (!std::isfinite(dutyRatePercent) || dutyRatePercent < 0.0 || dutyRatePercent > 100.0) {
        throw InvalidLogisticsDataException("Duty rate percent must be within [0, 100]", "dutyRatePercent");
    }
}

double CustomsDeclaration::calculateCustomsDuty(const Cargo& cargo) const {
    return cargo.declaredValue() * (dutyRatePercent_ / 100.0);
}

void CustomsDeclaration::verifyCrossBorderCompliance(const Address& origin,
                                                     const Address& destination,
                                                     const Cargo& cargo) const {
    if (hsCode_.size() < 4) {
        throw CustomsClearanceException(declarationNumber_,
                                        "Invalid HS code: must contain at least 4 characters");
    }
    if (!origin.isInternationalRelativeTo(destination)) {
        throw CustomsClearanceException(declarationNumber_,
                                        "Origin and destination are in the same country");
    }
    if (cargo.cargoId() != cargoId_) {
        throw CustomsClearanceException(declarationNumber_,
                                        "Cargo ID does not match declaration");
    }
    if (origin.country() != originCountry_) {
        throw CustomsClearanceException(declarationNumber_,
                                        "Origin country does not match declaration");
    }
    if (destination.country() != destinationCountry_) {
        throw CustomsClearanceException(declarationNumber_,
                                        "Destination country does not match declaration");
    }
    if (const auto* hazmat = dynamic_cast<const HazardousCargo*>(&cargo)) {
        hazmat->validateAdrCompliance();
    }
}

double CustomsDeclaration::clearCustoms(const Address& origin,
                                        const Address& destination,
                                        const Cargo& cargo) {
    verifyCrossBorderCompliance(origin, destination, cargo);
    isCleared_ = true;
    return calculateCustomsDuty(cargo);
}

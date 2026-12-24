/**
 * @file CargoAndCustoms.h
 * @brief Грузы, габариты, специализированные категории грузов и таможенное оформление.
 * @details Содержит 7 доменных классов: CargoDimensions, Cargo, FragileCargo, PerishableCargo,
 * HazardousCargo, ExpressCargo, CustomsDeclaration.
 */

#ifndef LOGISTICS_CARGO_AND_CUSTOMS_H
#define LOGISTICS_CARGO_AND_CUSTOMS_H

#include "GeoAndRouting.h"
#include "LogisticsExceptions.h"
#include <string>

class CargoDimensions {
public:
    CargoDimensions(double lengthCm = 100.0,
                    double widthCm = 80.0,
                    double heightCm = 80.0,
                    double weightKg = 50.0);

    double calculateVolumeCubicMeters() const;
    double calculateVolumetricWeightKg() const;
    bool fitsInContainer(const CargoDimensions& containerBounds) const;

    double lengthCm() const noexcept { return lengthCm_; }
    double widthCm() const noexcept { return widthCm_; }
    double heightCm() const noexcept { return heightCm_; }
    double weightKg() const noexcept { return weightKg_; }

private:
    double lengthCm_;
    double widthCm_;
    double heightCm_;
    double weightKg_;
};

class Cargo {
public:
    Cargo(const std::string& cargoId,
          const std::string& description,
          const CargoDimensions& dimensions,
          double declaredValue,
          int priorityLevel = 2,
          bool isInsured = false);
    virtual ~Cargo() = default;

    virtual double calculateHandlingFee() const;
    virtual bool requiresSpecialTransport() const;
    double assessRiskScore() const;
    void markInsured();

    const std::string& cargoId() const noexcept { return cargoId_; }
    const std::string& description() const noexcept { return description_; }
    const CargoDimensions& dimensions() const noexcept { return dimensions_; }
    double declaredValue() const noexcept { return declaredValue_; }
    int priorityLevel() const noexcept { return priorityLevel_; }
    bool isInsured() const noexcept { return isInsured_; }

private:
    std::string cargoId_;
    std::string description_;
    CargoDimensions dimensions_;
    double declaredValue_;
    int priorityLevel_;
    bool isInsured_;
};

class FragileCargo : public Cargo {
public:
    FragileCargo(const std::string& cargoId,
                 const std::string& description,
                 const CargoDimensions& dimensions,
                 double declaredValue,
                 double maxGForce,
                 const std::string& packagingType,
                 int fragilityGrade,
                 bool shockSensorInstalled = false);

    double calculateHandlingFee() const override;
    bool requiresSpecialTransport() const override;
    bool verifyPackagingSafety(double expectedVibrationG) const;
    void installShockSensor();

    double maxGForce() const noexcept { return maxGForce_; }
    bool shockSensorInstalled() const noexcept { return shockSensorInstalled_; }
    const std::string& packagingType() const noexcept { return packagingType_; }
    int fragilityGrade() const noexcept { return fragilityGrade_; }

private:
    double maxGForce_;
    bool shockSensorInstalled_;
    std::string packagingType_;
    int fragilityGrade_;
};

class PerishableCargo : public Cargo {
public:
    PerishableCargo(const std::string& cargoId,
                    const std::string& description,
                    const CargoDimensions& dimensions,
                    double declaredValue,
                    double minTempC,
                    double maxTempC,
                    double shelfLifeHours);

    double calculateHandlingFee() const override;
    bool requiresSpecialTransport() const override;
    void checkTemperatureCompliance(double actualTempC) const;
    double advanceTransitTime(double hoursPassed);

    double minTempC() const noexcept { return minTempC_; }
    double maxTempC() const noexcept { return maxTempC_; }
    double shelfLifeHours() const noexcept { return shelfLifeHours_; }
    double elapsedHours() const noexcept { return elapsedHours_; }

private:
    double minTempC_;
    double maxTempC_;
    double shelfLifeHours_;
    double elapsedHours_;
};

class HazardousCargo : public Cargo {
public:
    HazardousCargo(const std::string& cargoId,
                   const std::string& description,
                   const CargoDimensions& dimensions,
                   double declaredValue,
                   int hazardClass,
                   const std::string& unCode,
                   bool requiresEscort,
                   bool adrCertificateValid = true);

    double calculateHandlingFee() const override;
    bool requiresSpecialTransport() const override;
    void validateAdrCompliance() const;
    double calculateHazardSurcharge(double distanceKm) const;

    int hazardClass() const noexcept { return hazardClass_; }
    const std::string& unCode() const noexcept { return unCode_; }
    bool requiresEscort() const noexcept { return requiresEscort_; }
    bool adrCertificateValid() const noexcept { return adrCertificateValid_; }

private:
    int hazardClass_;
    std::string unCode_;
    bool requiresEscort_;
    bool adrCertificateValid_;
};

class ExpressCargo : public Cargo {
public:
    ExpressCargo(const std::string& cargoId,
                 const std::string& description,
                 const CargoDimensions& dimensions,
                 double declaredValue,
                 double maxDeliveryHours,
                 const std::string& expressTier,
                 double penaltyPerLateHour,
                 bool guaranteedSlot = true);

    double calculateHandlingFee() const override;
    bool requiresSpecialTransport() const override;
    double calculateLatePenalty(double actualDeliveryHours) const;
    bool canMeetDeadline(double estimatedTransitHours) const;

    double maxDeliveryHours() const noexcept { return maxDeliveryHours_; }
    const std::string& expressTier() const noexcept { return expressTier_; }
    bool guaranteedSlot() const noexcept { return guaranteedSlot_; }
    double penaltyPerLateHour() const noexcept { return penaltyPerLateHour_; }

private:
    double maxDeliveryHours_;
    std::string expressTier_;
    bool guaranteedSlot_;
    double penaltyPerLateHour_;
};

class CustomsDeclaration {
public:
    CustomsDeclaration(const std::string& declarationNumber,
                       const std::string& cargoId,
                       const std::string& originCountry,
                       const std::string& destinationCountry,
                       const std::string& hsCode,
                       double dutyRatePercent);

    double calculateCustomsDuty(const Cargo& cargo) const;
    void verifyCrossBorderCompliance(const Address& origin,
                                     const Address& destination,
                                     const Cargo& cargo) const;
    double clearCustoms(const Address& origin,
                        const Address& destination,
                        const Cargo& cargo);

    const std::string& declarationNumber() const noexcept { return declarationNumber_; }
    const std::string& cargoId() const noexcept { return cargoId_; }
    const std::string& originCountry() const noexcept { return originCountry_; }
    const std::string& destinationCountry() const noexcept { return destinationCountry_; }
    const std::string& hsCode() const noexcept { return hsCode_; }
    double dutyRatePercent() const noexcept { return dutyRatePercent_; }
    bool isCleared() const noexcept { return isCleared_; }

private:
    std::string declarationNumber_;
    std::string cargoId_;
    std::string originCountry_;
    std::string destinationCountry_;
    std::string hsCode_;
    double dutyRatePercent_;
    bool isCleared_;
};

#endif // LOGISTICS_CARGO_AND_CUSTOMS_H

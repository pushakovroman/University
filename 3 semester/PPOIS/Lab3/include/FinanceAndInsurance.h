/**
 * @file FinanceAndInsurance.h
 * @brief Страхование, счета, платежи, налоги, зарплаты, финансовый счёт и анализ прибыли.
 * @details Содержит 7 доменных классов: InsurancePolicy, Invoice, Payment, TaxCalculator,
 * PayrollManager, FinanceAccount, ProfitAnalyzer.
 */

#ifndef LOGISTICS_FINANCE_AND_INSURANCE_H
#define LOGISTICS_FINANCE_AND_INSURANCE_H

#include "CargoAndCustoms.h"
#include "CustomersAndOrders.h"
#include "FleetAndVehicles.h"
#include "LogisticsExceptions.h"
#include "StaffAndMaintenance.h"
#include <string>
#include <vector>

class InsurancePolicy {
public:
    InsurancePolicy(const std::string& policyNumber,
                    const std::string& insuredEntityId,
                    double coverageLimit,
                    double premiumAmount,
                    int expiryYear,
                    bool active = true);

    void validateActiveInYear(int currentYear) const;
    double calculateClaimPayout(double damageAmount, int currentYear) const;
    void renewPolicy(int newExpiryYear, double newPremium);

    const std::string& policyNumber() const noexcept { return policyNumber_; }
    const std::string& insuredEntityId() const noexcept { return insuredEntityId_; }
    double coverageLimit() const noexcept { return coverageLimit_; }
    double premiumAmount() const noexcept { return premiumAmount_; }
    int expiryYear() const noexcept { return expiryYear_; }
    bool isActive() const noexcept { return active_; }

private:
    std::string policyNumber_;
    std::string insuredEntityId_;
    double coverageLimit_;
    double premiumAmount_;
    int expiryYear_;
    bool active_;
};

class Invoice {
public:
    Invoice(const std::string& invoiceNumber,
            const std::string& orderId,
            const std::string& customerId,
            double subtotal,
            double taxAmount);

    double calculateTotalDue() const;
    void markPaid();
    void applyLateFee(double feePercent);

    const std::string& invoiceNumber() const noexcept { return invoiceNumber_; }
    const std::string& orderId() const noexcept { return orderId_; }
    const std::string& customerId() const noexcept { return customerId_; }
    double subtotal() const noexcept { return subtotal_; }
    double taxAmount() const noexcept { return taxAmount_; }
    bool isPaid() const noexcept { return paid_; }

private:
    std::string invoiceNumber_;
    std::string orderId_;
    std::string customerId_;
    double subtotal_;
    double taxAmount_;
    bool paid_;
};

class Payment {
public:
    Payment(const std::string& paymentId,
            const std::string& invoiceNumber,
            double amount,
            const std::string& method = "BankTransfer");

    void processPayment(Invoice& invoice, Customer& customer);
    bool isHighValuePayment() const;
    std::string generateReceipt() const;

    const std::string& paymentId() const noexcept { return paymentId_; }
    const std::string& invoiceNumber() const noexcept { return invoiceNumber_; }
    double amount() const noexcept { return amount_; }
    const std::string& method() const noexcept { return method_; }
    bool isConfirmed() const noexcept { return confirmed_; }

private:
    std::string paymentId_;
    std::string invoiceNumber_;
    double amount_;
    std::string method_;
    bool confirmed_;
};

class TaxCalculator {
public:
    TaxCalculator(const std::string& jurisdiction = "BY",
                  double vatRatePercent = 20.0,
                  double corporateTaxRatePercent = 18.0,
                  double customsDutyFactor = 1.05);

    double calculateVat(double netAmount) const;
    double calculateCorporateTax(double grossProfit) const;
    double calculateTotalTaxBurden(double revenue, double taxableProfit) const;

    const std::string& jurisdiction() const noexcept { return jurisdiction_; }
    double vatRatePercent() const noexcept { return vatRatePercent_; }
    double corporateTaxRatePercent() const noexcept { return corporateTaxRatePercent_; }
    double customsDutyFactor() const noexcept { return customsDutyFactor_; }

private:
    std::string jurisdiction_;
    double vatRatePercent_;
    double corporateTaxRatePercent_;
    double customsDutyFactor_;
};

class PayrollManager {
public:
    PayrollManager(const std::string& departmentCode = "HR-PAY-01",
                   double bonusPoolPercent = 5.0,
                   double taxWithholdingRate = 13.0);

    double calculateNetSalary(const Employee& employee) const;
    double processPayroll(const std::vector<Employee*>& staff, double& companyBalance);
    double estimateAnnualPayroll(const std::vector<Employee*>& staff) const;

    const std::string& departmentCode() const noexcept { return departmentCode_; }
    double totalPaidYtd() const noexcept { return totalPaidYtd_; }
    double bonusPoolPercent() const noexcept { return bonusPoolPercent_; }
    double taxWithholdingRate() const noexcept { return taxWithholdingRate_; }

private:
    std::string departmentCode_;
    double totalPaidYtd_;
    double bonusPoolPercent_;
    double taxWithholdingRate_;
};

class FinanceAccount {
public:
    FinanceAccount(const std::string& accountNumber = "BY88LOGI0000123456789",
                   double initialBalance = 250000.0,
                   double reserveMinimum = 20000.0);

    void depositRevenue(double amount);
    void withdrawExpense(double amount);
    void collectInvoicePayment(Invoice& invoice, Customer& customer, Payment& payment);
    double calculateReserveRatio() const;

    const std::string& accountNumber() const noexcept { return accountNumber_; }
    double companyBalance() const noexcept { return companyBalance_; }
    double totalRevenue() const noexcept { return totalRevenue_; }
    double totalExpenses() const noexcept { return totalExpenses_; }
    double reserveMinimum() const noexcept { return reserveMinimum_; }

private:
    std::string accountNumber_;
    double companyBalance_;
    double totalRevenue_;
    double totalExpenses_;
    double reserveMinimum_;
};

class ProfitAnalyzer {
public:
    explicit ProfitAnalyzer(const std::string& periodLabel = "Q2-2026");

    void recordFinancials(double revenue,
                          double fuelExpense,
                          double maintenanceExpense,
                          double payrollExpense);
    double calculateNetProfit(const TaxCalculator& taxCalculator) const;
    double calculateProfitMarginPercent() const;
    std::string generateFinancialSummary(const TaxCalculator& taxCalculator) const;

    const std::string& periodLabel() const noexcept { return periodLabel_; }
    double revenueTotal() const noexcept { return revenueTotal_; }
    double fuelExpenseTotal() const noexcept { return fuelExpenseTotal_; }
    double maintenanceExpenseTotal() const noexcept { return maintenanceExpenseTotal_; }
    double payrollExpenseTotal() const noexcept { return payrollExpenseTotal_; }

private:
    std::string periodLabel_;
    double revenueTotal_;
    double fuelExpenseTotal_;
    double maintenanceExpenseTotal_;
    double payrollExpenseTotal_;
};

#endif // LOGISTICS_FINANCE_AND_INSURANCE_H

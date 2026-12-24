/**
 * @file FinanceAndInsurance.cpp
 * @brief Реализация страхования, счетов, платежей, налогов, зарплат, финансового счёта и анализа прибыли.
 */

#include "FinanceAndInsurance.h"

#include <algorithm>
#include <iomanip>
#include <sstream>

// ============================================================================
// InsurancePolicy
// ============================================================================

InsurancePolicy::InsurancePolicy(const std::string& policyNumber,
                                 const std::string& insuredEntityId,
                                 double coverageLimit,
                                 double premiumAmount,
                                 int expiryYear,
                                 bool active)
    : policyNumber_(policyNumber),
      insuredEntityId_(insuredEntityId),
      coverageLimit_(coverageLimit),
      premiumAmount_(premiumAmount),
      expiryYear_(expiryYear),
      active_(active) {
    if (policyNumber_.empty()) {
        throw InvalidLogisticsDataException("Policy number cannot be empty", "policyNumber");
    }
    if (insuredEntityId_.empty()) {
        throw InvalidLogisticsDataException("Insured entity ID cannot be empty", "insuredEntityId");
    }
    if (coverageLimit_ <= 0.0) {
        throw InvalidLogisticsDataException("Coverage limit must be positive", "coverageLimit");
    }
    if (premiumAmount_ < 0.0) {
        throw InvalidLogisticsDataException("Premium amount cannot be negative", "premiumAmount");
    }
    if (expiryYear_ < 2000) {
        throw InvalidLogisticsDataException("Expiry year must be >= 2000", "expiryYear");
    }
}

void InsurancePolicy::validateActiveInYear(int currentYear) const {
    if (!active_) {
        throw InsuranceExpiredException(policyNumber_, "Policy is inactive");
    }
    if (currentYear > expiryYear_) {
        throw InsuranceExpiredException(
            policyNumber_,
            "Policy expired in " + std::to_string(expiryYear_) +
                " (checked for year " + std::to_string(currentYear) + ")");
    }
}

double InsurancePolicy::calculateClaimPayout(double damageAmount, int currentYear) const {
    validateActiveInYear(currentYear);
    if (damageAmount < 0.0) {
        throw InvalidLogisticsDataException("Damage amount cannot be negative", "damageAmount");
    }
    return std::min(damageAmount, coverageLimit_);
}

void InsurancePolicy::renewPolicy(int newExpiryYear, double newPremium) {
    if (newExpiryYear <= expiryYear_) {
        throw InvalidLogisticsDataException(
            "New expiry year must exceed current expiry year", "newExpiryYear");
    }
    if (newPremium < 0.0) {
        throw InvalidLogisticsDataException("New premium cannot be negative", "newPremium");
    }
    expiryYear_ = newExpiryYear;
    premiumAmount_ = newPremium;
    active_ = true;
}

// ============================================================================
// Invoice
// ============================================================================

Invoice::Invoice(const std::string& invoiceNumber,
                 const std::string& orderId,
                 const std::string& customerId,
                 double subtotal,
                 double taxAmount)
    : invoiceNumber_(invoiceNumber),
      orderId_(orderId),
      customerId_(customerId),
      subtotal_(subtotal),
      taxAmount_(taxAmount),
      paid_(false) {
    if (invoiceNumber_.empty()) {
        throw InvalidLogisticsDataException("Invoice number cannot be empty", "invoiceNumber");
    }
    if (orderId_.empty()) {
        throw InvalidLogisticsDataException("Order ID cannot be empty", "orderId");
    }
    if (customerId_.empty()) {
        throw InvalidLogisticsDataException("Customer ID cannot be empty", "customerId");
    }
    if (subtotal_ < 0.0) {
        throw InvalidLogisticsDataException("Invoice subtotal cannot be negative", "subtotal");
    }
    if (taxAmount_ < 0.0) {
        throw InvalidLogisticsDataException("Invoice tax amount cannot be negative", "taxAmount");
    }
}

double Invoice::calculateTotalDue() const {
    return subtotal_ + taxAmount_;
}

void Invoice::markPaid() {
    if (paid_) {
        throw InvalidLogisticsDataException("Invoice is already paid: " + invoiceNumber_, "paid");
    }
    paid_ = true;
}

void Invoice::applyLateFee(double feePercent) {
    if (paid_) {
        throw InvalidLogisticsDataException(
            "Cannot apply late fee to a paid invoice: " + invoiceNumber_, "paid");
    }
    if (feePercent <= 0.0) {
        throw InvalidLogisticsDataException("Late fee percent must be positive", "feePercent");
    }
    subtotal_ += subtotal_ * (feePercent / 100.0);
}

// ============================================================================
// Payment
// ============================================================================

Payment::Payment(const std::string& paymentId,
                 const std::string& invoiceNumber,
                 double amount,
                 const std::string& method)
    : paymentId_(paymentId),
      invoiceNumber_(invoiceNumber),
      amount_(amount),
      method_(method),
      confirmed_(false) {
    if (paymentId_.empty()) {
        throw InvalidLogisticsDataException("Payment ID cannot be empty", "paymentId");
    }
    if (invoiceNumber_.empty()) {
        throw InvalidLogisticsDataException("Invoice number cannot be empty", "invoiceNumber");
    }
    if (amount_ <= 0.0) {
        throw InvalidLogisticsDataException("Payment amount must be positive", "amount");
    }
    if (method_.empty()) {
        throw InvalidLogisticsDataException("Payment method cannot be empty", "method");
    }
}

void Payment::processPayment(Invoice& invoice, Customer& customer) {
    if (confirmed_) {
        throw InvalidLogisticsDataException(
            "Payment is already confirmed: " + paymentId_, "confirmed");
    }
    if (invoice.invoiceNumber() != invoiceNumber_) {
        throw InvalidLogisticsDataException(
            "Invoice number mismatch: expected " + invoiceNumber_ + ", got " +
                invoice.invoiceNumber(),
            "invoiceNumber");
    }
    if (invoice.isPaid()) {
        throw InvalidLogisticsDataException(
            "Invoice is already paid: " + invoice.invoiceNumber(), "invoice");
    }
    const double totalDue = invoice.calculateTotalDue();
    if (amount_ + 1e-6 < totalDue) {
        throw InsufficientBudgetException(totalDue, amount_);
    }
    if (customer.balanceDue() > 0.0) {
        customer.recordPayment(std::min(amount_, customer.balanceDue()));
    }
    invoice.markPaid();
    confirmed_ = true;
}

bool Payment::isHighValuePayment() const {
    return amount_ >= 10000.0;
}

std::string Payment::generateReceipt() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "Payment Receipt [" << paymentId_ << "] | Invoice: " << invoiceNumber_
        << " | Amount: $" << amount_ << " | Method: " << method_
        << " | Status: " << (confirmed_ ? "CONFIRMED" : "PENDING");
    return oss.str();
}

// ============================================================================
// TaxCalculator
// ============================================================================

TaxCalculator::TaxCalculator(const std::string& jurisdiction,
                             double vatRatePercent,
                             double corporateTaxRatePercent,
                             double customsDutyFactor)
    : jurisdiction_(jurisdiction),
      vatRatePercent_(vatRatePercent),
      corporateTaxRatePercent_(corporateTaxRatePercent),
      customsDutyFactor_(customsDutyFactor) {
    if (jurisdiction_.empty()) {
        throw InvalidLogisticsDataException("Tax jurisdiction cannot be empty", "jurisdiction");
    }
    if (vatRatePercent_ < 0.0 || vatRatePercent_ > 100.0) {
        throw InvalidLogisticsDataException("VAT rate must be in [0, 100]", "vatRatePercent");
    }
    if (corporateTaxRatePercent_ < 0.0 || corporateTaxRatePercent_ > 100.0) {
        throw InvalidLogisticsDataException("Corporate tax rate must be in [0, 100]",
                                            "corporateTaxRatePercent");
    }
    if (customsDutyFactor_ <= 0.0) {
        throw InvalidLogisticsDataException("Customs duty factor must be positive",
                                            "customsDutyFactor");
    }
}

double TaxCalculator::calculateVat(double netAmount) const {
    if (netAmount < 0.0) {
        throw InvalidLogisticsDataException("Net amount cannot be negative", "netAmount");
    }
    return netAmount * (vatRatePercent_ / 100.0);
}

double TaxCalculator::calculateCorporateTax(double grossProfit) const {
    return grossProfit > 0.0 ? grossProfit * (corporateTaxRatePercent_ / 100.0) : 0.0;
}

double TaxCalculator::calculateTotalTaxBurden(double revenue, double taxableProfit) const {
    if (revenue < 0.0) {
        throw InvalidLogisticsDataException("Revenue cannot be negative", "revenue");
    }
    return calculateVat(revenue) + calculateCorporateTax(taxableProfit);
}

// ============================================================================
// PayrollManager
// ============================================================================

PayrollManager::PayrollManager(const std::string& departmentCode,
                               double bonusPoolPercent,
                               double taxWithholdingRate)
    : departmentCode_(departmentCode),
      totalPaidYtd_(0.0),
      bonusPoolPercent_(bonusPoolPercent),
      taxWithholdingRate_(taxWithholdingRate) {
    if (departmentCode_.empty()) {
        throw InvalidLogisticsDataException("Department code cannot be empty", "departmentCode");
    }
    if (bonusPoolPercent_ < 0.0 || bonusPoolPercent_ > 100.0) {
        throw InvalidLogisticsDataException("Bonus pool percent must be in [0, 100]",
                                            "bonusPoolPercent");
    }
    if (taxWithholdingRate_ < 0.0 || taxWithholdingRate_ > 80.0) {
        throw InvalidLogisticsDataException("Tax withholding rate must be in [0, 80]",
                                            "taxWithholdingRate");
    }
}

double PayrollManager::calculateNetSalary(const Employee& employee) const {
    const double gross = employee.calculateMonthlySalary() * (1.0 + bonusPoolPercent_ / 100.0);
    return gross * (1.0 - taxWithholdingRate_ / 100.0);
}

double PayrollManager::processPayroll(const std::vector<Employee*>& staff, double& companyBalance) {
    if (companyBalance < 0.0) {
        throw InvalidLogisticsDataException("Company balance cannot be negative", "companyBalance");
    }
    double totalGross = 0.0;
    for (const Employee* employee : staff) {
        if (employee != nullptr) {
            totalGross += employee->calculateMonthlySalary() * (1.0 + bonusPoolPercent_ / 100.0);
        }
    }
    if (totalGross > companyBalance) {
        throw InsufficientBudgetException(totalGross, companyBalance);
    }
    companyBalance -= totalGross;
    totalPaidYtd_ += totalGross;
    return totalGross;
}

double PayrollManager::estimateAnnualPayroll(const std::vector<Employee*>& staff) const {
    double totalGross = 0.0;
    for (const Employee* employee : staff) {
        if (employee != nullptr) {
            totalGross += employee->calculateMonthlySalary() * (1.0 + bonusPoolPercent_ / 100.0);
        }
    }
    return totalGross * 12.0;
}

// ============================================================================
// FinanceAccount
// ============================================================================

FinanceAccount::FinanceAccount(const std::string& accountNumber,
                               double initialBalance,
                               double reserveMinimum)
    : accountNumber_(accountNumber),
      companyBalance_(initialBalance),
      totalRevenue_(0.0),
      totalExpenses_(0.0),
      reserveMinimum_(reserveMinimum) {
    if (accountNumber_.empty()) {
        throw InvalidLogisticsDataException("Account number cannot be empty", "accountNumber");
    }
    if (initialBalance < 0.0) {
        throw InvalidLogisticsDataException("Initial balance cannot be negative", "initialBalance");
    }
    if (reserveMinimum_ < 0.0) {
        throw InvalidLogisticsDataException("Reserve minimum cannot be negative", "reserveMinimum");
    }
}

void FinanceAccount::depositRevenue(double amount) {
    if (amount <= 0.0) {
        throw InvalidLogisticsDataException("Deposit amount must be positive", "amount");
    }
    companyBalance_ += amount;
    totalRevenue_ += amount;
}

void FinanceAccount::withdrawExpense(double amount) {
    if (amount <= 0.0) {
        throw InvalidLogisticsDataException("Withdrawal amount must be positive", "amount");
    }
    if (companyBalance_ - amount < reserveMinimum_) {
        throw InsufficientBudgetException(amount, std::max(0.0, companyBalance_ - reserveMinimum_));
    }
    companyBalance_ -= amount;
    totalExpenses_ += amount;
}

void FinanceAccount::collectInvoicePayment(Invoice& invoice,
                                           Customer& customer,
                                           Payment& payment) {
    payment.processPayment(invoice, customer);
    depositRevenue(payment.amount());
}

double FinanceAccount::calculateReserveRatio() const {
    if (reserveMinimum_ <= 0.0) {
        return 1.0;
    }
    return companyBalance_ / reserveMinimum_;
}

// ============================================================================
// ProfitAnalyzer
// ============================================================================

ProfitAnalyzer::ProfitAnalyzer(const std::string& periodLabel)
    : periodLabel_(periodLabel),
      revenueTotal_(0.0),
      fuelExpenseTotal_(0.0),
      maintenanceExpenseTotal_(0.0),
      payrollExpenseTotal_(0.0) {
    if (periodLabel_.empty()) {
        throw InvalidLogisticsDataException("Period label cannot be empty", "periodLabel");
    }
}

void ProfitAnalyzer::recordFinancials(double revenue,
                                      double fuelExpense,
                                      double maintenanceExpense,
                                      double payrollExpense) {
    if (revenue < 0.0) {
        throw InvalidLogisticsDataException("Revenue cannot be negative", "revenue");
    }
    if (fuelExpense < 0.0) {
        throw InvalidLogisticsDataException("Fuel expense cannot be negative", "fuelExpense");
    }
    if (maintenanceExpense < 0.0) {
        throw InvalidLogisticsDataException("Maintenance expense cannot be negative",
                                            "maintenanceExpense");
    }
    if (payrollExpense < 0.0) {
        throw InvalidLogisticsDataException("Payroll expense cannot be negative", "payrollExpense");
    }
    revenueTotal_ += revenue;
    fuelExpenseTotal_ += fuelExpense;
    maintenanceExpenseTotal_ += maintenanceExpense;
    payrollExpenseTotal_ += payrollExpense;
}

double ProfitAnalyzer::calculateNetProfit(const TaxCalculator& taxCalculator) const {
    const double totalExpenses =
        fuelExpenseTotal_ + maintenanceExpenseTotal_ + payrollExpenseTotal_;
    const double grossProfit = revenueTotal_ - totalExpenses;
    return grossProfit - taxCalculator.calculateCorporateTax(grossProfit);
}

double ProfitAnalyzer::calculateProfitMarginPercent() const {
    if (revenueTotal_ <= 0.0) {
        return 0.0;
    }
    const double totalExpenses =
        fuelExpenseTotal_ + maintenanceExpenseTotal_ + payrollExpenseTotal_;
    const double grossProfit = revenueTotal_ - totalExpenses;
    return (grossProfit / revenueTotal_) * 100.0;
}

std::string ProfitAnalyzer::generateFinancialSummary(const TaxCalculator& taxCalculator) const {
    const double totalExpenses =
        fuelExpenseTotal_ + maintenanceExpenseTotal_ + payrollExpenseTotal_;
    const double grossProfit = revenueTotal_ - totalExpenses;
    const double corporateTax = taxCalculator.calculateCorporateTax(grossProfit);
    const double netProfit = grossProfit - corporateTax;

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "Financial Summary [" << periodLabel_ << "] (" << taxCalculator.jurisdiction() << ")\n"
        << "  Revenue:          $" << revenueTotal_ << "\n"
        << "  Fuel Expenses:    $" << fuelExpenseTotal_ << "\n"
        << "  Maintenance Exp.: $" << maintenanceExpenseTotal_ << "\n"
        << "  Payroll Expenses: $" << payrollExpenseTotal_ << "\n"
        << "  Gross Profit:     $" << grossProfit << "\n"
        << "  Corporate Tax:    $" << corporateTax << "\n"
        << "  Net Profit:       $" << netProfit << "\n"
        << "  Profit Margin:    " << calculateProfitMarginPercent() << "%";
    return oss.str();
}

#include "LendingService.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include "Borrower.h"
#include "BorrowerRegistry.h"
#include "Equipment.h"
#include "EquipmentInventory.h"
#include "EquipmentType.h"
#include "return_processing.h"

namespace
{

// Staff-facing reason for an eligibility result other than Eligible.
std::string describeIneligibility(BorrowerEligibility eligibility)
{
    switch (eligibility)
    {
        case BorrowerEligibility::Suspended:
            return "The borrower's account is suspended";
        case BorrowerEligibility::OverdueLoans:
            return "The borrower has overdue loans";
        case BorrowerEligibility::LoanLimitReached:
            return "The borrower has reached their loan limit";
        case BorrowerEligibility::Eligible:
            break;
    }
    return "The borrower is not eligible";
}

}

LendingService::LendingService(EquipmentInventory& inventory, BorrowerRegistry& borrowers)
    : inventory_(inventory), borrowers_(borrowers)
{
}

Loan LendingService::checkOut(const std::string& assetTag, const std::string& borrowerId, const Date& today)
{
    // Check everything first. Nothing changes until every check has passed.
    Equipment* item = inventory_.findByAssetTag(assetTag);
    if (item == nullptr)
    {
        throw std::runtime_error("No equipment with asset tag " + assetTag);
    }

    const Borrower* borrower = borrowers_.findById(borrowerId);
    if (borrower == nullptr)
    {
        throw std::runtime_error("No borrower with ID " + borrowerId);
    }

    if (!item->isAvailable() || findActiveLoan(assetTag).has_value())
    {
        throw std::runtime_error(assetTag + " is not available for checkout");
    }

    const EquipmentType* type = inventory_.getType(item->getCategory());
    if (type == nullptr)
    {
        throw std::runtime_error("The category " + item->getCategory() + " is not in the catalog");
    }

    if (type->isFacultyOnly() && !borrower->isFaculty())
    {
        throw std::runtime_error(type->getTypeName() + " equipment is for faculty only");
    }

    const Loan* overdueLoan = findOverdueLoan(borrowerId, today);
    const BorrowerEligibility eligibility =
        borrower->checkEligibility(countActiveLoans(borrowerId), overdueLoan != nullptr);
    if (eligibility != BorrowerEligibility::Eligible)
    {
        std::string reason = describeIneligibility(eligibility);
        if (eligibility == BorrowerEligibility::OverdueLoans && overdueLoan != nullptr)
        {
            reason += " (" + overdueLoan->getLoanId() + ")";
        }
        throw std::runtime_error(reason);
    }

    Loan loan(makeLoanId(), assetTag, borrowerId, today, type->calculateDueDate(today));
    Loan copyForCaller = loan;

    // Make room first, so adding the loan after the item changes cannot fail.
    loans_.reserve(loans_.size() + 1);
    item->markCheckedOut();
    static_assert(std::is_nothrow_move_constructible_v<Loan>);
    loans_.push_back(std::move(loan));
    ++nextLoanNumber_;

    return copyForCaller;
}

void LendingService::returnItem(const std::string& assetTag, const std::string& loanId,
                                const ReturnRecord& returnRecord)
{
    Loan* openLoan = nullptr;
    for (Loan& loan : loans_)
    {
        if (!loan.isClosed() && loan.getAssetTag() == assetTag && loan.getLoanId() == loanId)
        {
            openLoan = &loan;
            break;
        }
    }
    if (openLoan == nullptr)
    {
        throw std::runtime_error("No open loan for asset tag " + assetTag + " and loan ID " + loanId);
    }

    Equipment* item = inventory_.findByAssetTag(assetTag);
    if (item == nullptr)
    {
        throw std::runtime_error("No equipment with asset tag " + assetTag);
    }

    // Closes the loan and updates the item together, or changes neither (#41).
    processReturn(*openLoan, *item, returnRecord);
}

int LendingService::countActiveLoans(const std::string& borrowerId) const
{
    int count = 0;
    for (const Loan& loan : loans_)
    {
        if (!loan.isClosed() && loan.getBorrowerId() == borrowerId)
        {
            ++count;
        }
    }
    return count;
}

bool LendingService::hasOverdueLoans(const std::string& borrowerId, const Date& today) const
{
    return findOverdueLoan(borrowerId, today) != nullptr;
}

const Loan* LendingService::findOverdueLoan(const std::string& borrowerId, const Date& today) const
{
    for (const Loan& loan : loans_)
    {
        if (loan.getBorrowerId() == borrowerId && loan.isOverdue(today))
        {
            return &loan;
        }
    }
    return nullptr;
}

std::optional<Loan> LendingService::findActiveLoan(const std::string& assetTag) const
{
    for (const Loan& loan : loans_)
    {
        if (!loan.isClosed() && loan.getAssetTag() == assetTag)
        {
            return loan;
        }
    }
    return std::nullopt;
}

std::vector<Loan> LendingService::getOverdueLoans(const Date& today) const
{
    std::vector<Loan> overdue;
    for (const Loan& loan : loans_)
    {
        if (loan.isOverdue(today))
        {
            overdue.push_back(loan);
        }
    }
    return overdue;
}

std::vector<Loan> LendingService::getLoanHistory() const
{
    return loans_;
}

std::string LendingService::makeLoanId() const
{
    std::ostringstream id;
    id << "L-" << std::setw(4) << std::setfill('0') << nextLoanNumber_;
    return id.str();
}

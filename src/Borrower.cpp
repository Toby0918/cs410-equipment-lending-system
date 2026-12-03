#include "Borrower.h"

#include <stdexcept>

namespace
{
// Required fields must contain at least one non-whitespace character.
bool isBlank(const std::string& value)
{
    return value.find_first_not_of(" \t\r\n\v\f") == std::string::npos;
}
}

Borrower::Borrower(
    const std::string& borrowerId,
    const std::string& name,
    const std::string& email,
    BorrowerType type,
    BorrowerStatus status
)
    : borrowerId_(borrowerId),
      name_(name),
      email_(email),
      type_(type),
      status_(status)
{
    if (isBlank(borrowerId))
    {
        throw std::runtime_error("Borrower ID is required.");
    }
    if (isBlank(name))
    {
        throw std::runtime_error("Borrower name is required.");
    }
    if (isBlank(email))
    {
        throw std::runtime_error("Borrower email is required.");
    }
}

const std::string& Borrower::getBorrowerId() const
{
    return borrowerId_;
}

const std::string& Borrower::getName() const
{
    return name_;
}

const std::string& Borrower::getEmail() const
{
    return email_;
}

BorrowerType Borrower::getType() const
{
    return type_;
}

BorrowerStatus Borrower::getStatus() const
{
    return status_;
}

bool Borrower::isFaculty() const
{
    return type_ == BorrowerType::Faculty;
}

void Borrower::setStatus(BorrowerStatus status)
{
    status_ = status;
}

int Borrower::getMaxActiveLoans() const
{
    if (type_ == BorrowerType::Faculty)
    {
        return kFacultyMaxActiveLoans;
    }
    return kStudentMaxActiveLoans;
}

bool Borrower::isEligible() const
{
    return status_ == BorrowerStatus::Active;
}

bool Borrower::canBorrowMore(int activeLoans) const
{
    if (activeLoans < 0)
    {
        throw std::runtime_error("Active loan count cannot be negative.");
    }
    return activeLoans < getMaxActiveLoans();
}

BorrowerEligibility Borrower::checkEligibility(int activeLoans, bool hasOverdueLoans) const
{
    if (!isEligible())
    {
        return BorrowerEligibility::Suspended;
    }
    if (hasOverdueLoans)
    {
        return BorrowerEligibility::OverdueLoans;
    }
    if (!canBorrowMore(activeLoans))
    {
        return BorrowerEligibility::LoanLimitReached;
    }
    return BorrowerEligibility::Eligible;
}

bool Borrower::canCheckOut(int activeLoans, bool hasOverdueLoans) const
{
    return checkEligibility(activeLoans, hasOverdueLoans) == BorrowerEligibility::Eligible;
}

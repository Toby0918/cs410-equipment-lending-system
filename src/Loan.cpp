#include "Loan.h"

#include <stdexcept>

Loan::Loan(
    const std::string& loanId,
    const std::string& assetTag,
    const std::string& borrowerId,
    const Date& checkoutDate,
    const Date& dueDate
)
    : loanId_(loanId),
      assetTag_(assetTag),
      borrowerId_(borrowerId),
      checkoutDate_(checkoutDate),
      dueDate_(dueDate)
{
    const auto isBlank = [](const std::string& id)
    {
        return id.find_first_not_of(" \t\r\n") == std::string::npos;
    };

    if (isBlank(loanId) || isBlank(assetTag) || isBlank(borrowerId))
    {
        throw std::runtime_error("A loan needs a loan ID, asset tag, and borrower ID");
    }

    // Same-day loans are allowed, so only an earlier due date is rejected.
    if (dueDate < checkoutDate)
    {
        throw std::runtime_error("The due date cannot be before the checkout date");
    }
}

const std::string& Loan::getLoanId() const
{
    return loanId_;
}

const std::string& Loan::getAssetTag() const
{
    return assetTag_;
}

const std::string& Loan::getBorrowerId() const
{
    return borrowerId_;
}

Date Loan::getCheckoutDate() const
{
    return checkoutDate_;
}

Date Loan::getDueDate() const
{
    return dueDate_;
}

const std::optional<ReturnRecord>& Loan::getReturnRecord() const
{
    return returnRecord_;
}

bool Loan::isClosed() const
{
    return returnRecord_.has_value();
}

bool Loan::isOverdue(const Date& today) const
{
    return !isClosed() && today > dueDate_;
}

void Loan::closeLoan(const ReturnRecord& returnRecord)
{
    if (isClosed())
    {
        throw std::runtime_error("Loan " + loanId_ + " is already closed");
    }

    if (returnRecord.getReturnDate() < checkoutDate_)
    {
        throw std::runtime_error("The return date cannot be before the checkout date");
    }

    returnRecord_ = returnRecord;
}

#pragma once

#include <optional>
#include <string>

#include "Date.h"
#include "ReturnRecord.h"

// One checkout of one item by one borrower.
class Loan
{
public:
    // Throws std::runtime_error if any ID is empty or the due date is before
    // the checkout date.
    Loan(
        const std::string& loanId,
        const std::string& assetTag,
        const std::string& borrowerId,
        const Date& checkoutDate,
        const Date& dueDate
    );

    const std::string& getLoanId() const;
    const std::string& getAssetTag() const;
    const std::string& getBorrowerId() const;
    Date getCheckoutDate() const;
    Date getDueDate() const;

    // Empty until the loan is closed.
    const std::optional<ReturnRecord>& getReturnRecord() const;

    // True once the item has been returned.
    bool isClosed() const;

    // True if the loan is still open and today is after the due date.
    bool isOverdue(const Date& today) const;

    // Closes the loan with the return details.
    // Throws std::runtime_error if the loan is already closed or the return
    // date is before the checkout date.
    void closeLoan(const ReturnRecord& returnRecord);

private:
    std::string loanId_;
    std::string assetTag_;
    std::string borrowerId_;
    Date checkoutDate_;
    Date dueDate_;
    std::optional<ReturnRecord> returnRecord_;
};

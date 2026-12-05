#pragma once

#include <optional>
#include <string>
#include <vector>

#include "Date.h"
#include "Loan.h"
#include "ReturnRecord.h"

class BorrowerRegistry;
class EquipmentInventory;

// Checks equipment out and back in, and keeps the history of every loan.
class LendingService
{
public:
    // Uses the team's inventory and borrower registry but does not own them.
    LendingService(EquipmentInventory& inventory, BorrowerRegistry& borrowers);

    // Checks the item out to the borrower and returns a copy of the new loan.
    // The due date comes from the item's equipment type.
    // Throws std::runtime_error if the item or borrower doesn't exist, the item
    // isn't Available, its category isn't in the catalog, the type is
    // faculty-only and the borrower isn't faculty, or the borrower isn't
    // eligible. A rejected checkout changes nothing.
    Loan checkOut(const std::string& assetTag, const std::string& borrowerId, const Date& today);

    // Closes the item's open loan and updates the item's status.
    // Throws std::runtime_error if the item has no open loan, or if the return
    // is rejected. A rejected return changes nothing.
    void returnItem(const std::string& assetTag, const ReturnRecord& returnRecord);

    // How many loans the borrower hasn't returned yet.
    int countActiveLoans(const std::string& borrowerId) const;

    // True if any of the borrower's open loans is overdue on `today`.
    bool hasOverdueLoans(const std::string& borrowerId, const Date& today) const;

    // The item's open loan (borrower and due date), or empty if it isn't out.
    std::optional<Loan> findActiveLoan(const std::string& assetTag) const;

    // Every open loan that is overdue on `today`.
    std::vector<Loan> getOverdueLoans(const Date& today) const;

    // Every loan ever made, open and closed, oldest first. Nothing is deleted.
    std::vector<Loan> getLoanHistory() const;

private:
    // The next loan ID, such as "L-0001".
    std::string makeLoanId() const;

    EquipmentInventory& inventory_;
    BorrowerRegistry& borrowers_;
    std::vector<Loan> loans_;
    int nextLoanNumber_ = 1;
};

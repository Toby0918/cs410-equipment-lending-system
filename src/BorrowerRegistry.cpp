#include "BorrowerRegistry.h"

#include <stdexcept>

void BorrowerRegistry::registerBorrower(const Borrower& borrower)
{
    const std::string& borrowerId = borrower.getBorrowerId();
    const auto [entry, inserted] = borrowers_.try_emplace(borrowerId, borrower);
    if (!inserted)
    {
        throw std::runtime_error("Borrower ID " + borrowerId + " is already registered.");
    }
    entry->second.setStatus(BorrowerStatus::Active);
}

Borrower* BorrowerRegistry::findById(const std::string& borrowerId)
{
    auto it = borrowers_.find(borrowerId);
    if (it == borrowers_.end())
    {
        return nullptr;
    }
    return &it->second;
}

const Borrower* BorrowerRegistry::findById(const std::string& borrowerId) const
{
    auto it = borrowers_.find(borrowerId);
    if (it == borrowers_.end())
    {
        return nullptr;
    }
    return &it->second;
}

bool BorrowerRegistry::contains(const std::string& borrowerId) const
{
    return borrowers_.count(borrowerId) > 0;
}

std::size_t BorrowerRegistry::size() const
{
    return borrowers_.size();
}

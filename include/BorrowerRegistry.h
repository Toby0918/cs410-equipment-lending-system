#pragma once

#include <cstddef>
#include <map>
#include <string>

#include "Borrower.h"

// Stores registered borrowers by university ID and looks them up (issues #3, #11).
class BorrowerRegistry
{
public:
    // Register a new active account. Throws std::runtime_error if the ID is already registered.
    void registerBorrower(const Borrower& borrower);

    // Return a pointer to the live record, or nullptr if the ID is not registered.
    // The pointer stays valid when more borrowers are registered.
    Borrower* findById(const std::string& borrowerId);

    // Read-only lookup. Returns nullptr if the ID is not registered.
    const Borrower* findById(const std::string& borrowerId) const;

    // True if the ID is registered.
    bool contains(const std::string& borrowerId) const;

    // Return how many borrowers are registered.
    std::size_t size() const;

private:
    std::map<std::string, Borrower> borrowers_;
};

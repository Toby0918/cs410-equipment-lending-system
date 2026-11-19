#pragma once

#include <string>

#include "Date.h"

// The condition of an item when it is returned.
enum class ReturnCondition
{
    Good,
    MinorDamage,
    MajorDamage,
    MissingParts
};

// The details of one return: date, condition, and damage notes.
class ReturnRecord
{
public:
    // Throws std::runtime_error if the condition is not Good and the damage
    // description is empty.
    ReturnRecord(
        const Date& returnDate,
        ReturnCondition condition,
        const std::string& damageDescription = ""
    );

    Date getReturnDate() const;
    ReturnCondition getCondition() const;
    const std::string& getDamageDescription() const;

    // True if the item came back damaged or missing parts.
    bool requiresMaintenance() const;

private:
    Date returnDate_;
    ReturnCondition condition_;
    std::string damageDescription_;
};

#include "ReturnRecord.h"

#include <stdexcept>

ReturnRecord::ReturnRecord(
    const Date& returnDate,
    ReturnCondition condition,
    const std::string& damageDescription
)
    : returnDate_(returnDate), condition_(condition), damageDescription_(damageDescription)
{
    // Maintenance needs to know what is wrong, so damage must be described.
    if (condition != ReturnCondition::Good
        && damageDescription.find_first_not_of(" \t\r\n\v\f") == std::string::npos)
    {
        throw std::runtime_error("A damaged return needs a damage description");
    }
}

Date ReturnRecord::getReturnDate() const
{
    return returnDate_;
}

ReturnCondition ReturnRecord::getCondition() const
{
    return condition_;
}

const std::string& ReturnRecord::getDamageDescription() const
{
    return damageDescription_;
}

bool ReturnRecord::requiresMaintenance() const
{
    return condition_ != ReturnCondition::Good;
}

#include "EquipmentType.h"

#include <stdexcept>

EquipmentType::EquipmentType(const std::string& typeName, int maxLoanDays, bool facultyOnly)
    : typeName_(typeName), maxLoanDays_(maxLoanDays), facultyOnly_(facultyOnly)
{
    // Same blank check as Loan's IDs.
    if (typeName.find_first_not_of(" \t\r\n") == std::string::npos)
    {
        throw std::runtime_error("An equipment type needs a name");
    }

    if (maxLoanDays < 1)
    {
        throw std::runtime_error("The loan period must be at least one day");
    }
}

const std::string& EquipmentType::getTypeName() const
{
    return typeName_;
}

int EquipmentType::getMaxLoanDays() const
{
    return maxLoanDays_;
}

bool EquipmentType::isFacultyOnly() const
{
    return facultyOnly_;
}

Date EquipmentType::calculateDueDate(const Date& startDate) const
{
    return startDate.addDays(maxLoanDays_);
}

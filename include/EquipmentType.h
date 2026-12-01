#pragma once

#include <string>

#include "Date.h"

// The lending policy for one category of equipment, such as "Laptop".
class EquipmentType
{
public:
    // Throws std::runtime_error if the name is empty or the loan period is
    // less than one day.
    EquipmentType(const std::string& typeName, int maxLoanDays, bool facultyOnly = false);

    const std::string& getTypeName() const;
    int getMaxLoanDays() const;

    // True if only faculty may borrow items of this type.
    bool isFacultyOnly() const;

    // Returns the due date for an item of this type checked out on startDate.
    Date calculateDueDate(const Date& startDate) const;

private:
    std::string typeName_;
    int maxLoanDays_;
    bool facultyOnly_;
};

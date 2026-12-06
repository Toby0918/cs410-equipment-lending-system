#pragma once

#include <string>

#include "Date.h"

// Describe the lending policy for one category of equipment, such as "Laptop".
// 描述一种设备类别的借用规则，例如 "Laptop"。
class EquipmentType
{
public:
    // Reject a blank category name or a loan period shorter than one day.
    // 类别名称为空白或借期少于一天时拒绝创建。
    EquipmentType(
        const std::string& typeName,
        int maxLoanDays,
        bool facultyOnly = false
    );

    // Return the category name used by the inventory catalog.
    // 返回库存目录使用的类别名称。
    const std::string& getTypeName() const;

    // Return the loan period in calendar days.
    // 返回以日历天数计算的借期。
    int getMaxLoanDays() const;

    // Report whether checkout is restricted to faculty.
    // 返回此类别是否仅允许教职人员借用。
    bool isFacultyOnly() const;

    // Calculate the due date from the checkout date and the category's loan period.
    // 根据借出日期和该类别的借期计算到期日。
    Date calculateDueDate(const Date& startDate) const;

private:
    std::string typeName_;
    int maxLoanDays_;
    bool facultyOnly_;
};

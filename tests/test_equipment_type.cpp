#include <gtest/gtest.h>

#include <stdexcept>

#include "EquipmentType.h"

TEST(EquipmentType, StoresNameAndLoanPeriod)
{
    const EquipmentType laptop("Laptop", 7);
    EXPECT_EQ(laptop.getTypeName(), "Laptop");
    EXPECT_EQ(laptop.getMaxLoanDays(), 7);
}

// Types are open to everyone unless marked faculty-only.
TEST(EquipmentType, FacultyOnlyIsOffByDefault)
{
    EXPECT_FALSE(EquipmentType("Laptop", 7).isFacultyOnly());
    EXPECT_TRUE(EquipmentType("Projector", 3, true).isFacultyOnly());
}

TEST(EquipmentType, RejectsBlankName)
{
    EXPECT_THROW(EquipmentType("", 7), std::runtime_error);
    EXPECT_THROW(EquipmentType(" \t", 7), std::runtime_error);
    EXPECT_THROW(EquipmentType("\v\f", 7), std::runtime_error);
}

// A loan period has to be at least one day.
TEST(EquipmentType, RejectsLoanPeriodUnderOneDay)
{
    EXPECT_THROW(EquipmentType("Laptop", 0), std::runtime_error);
    EXPECT_THROW(EquipmentType("Laptop", -3), std::runtime_error);
    EXPECT_NO_THROW(EquipmentType("Laptop", 1));
}

TEST(EquipmentType, DueDateAddsLoanPeriod)
{
    const EquipmentType laptop("Laptop", 7);
    EXPECT_EQ(laptop.calculateDueDate(Date(2026, 11, 2)), Date(2026, 11, 9));
}

// Different types give different due dates for the same checkout day.
TEST(EquipmentType, DueDateDependsOnType)
{
    const Date checkout(2026, 12, 1);
    EXPECT_EQ(EquipmentType("Laptop", 7).calculateDueDate(checkout), Date(2026, 12, 8));
    EXPECT_EQ(EquipmentType("Camera", 3).calculateDueDate(checkout), Date(2026, 12, 4));
}

TEST(EquipmentType, DueDateCrossesYearEnd)
{
    const EquipmentType laptop("Laptop", 7);
    EXPECT_EQ(laptop.calculateDueDate(Date(2026, 12, 29)), Date(2027, 1, 5));
}

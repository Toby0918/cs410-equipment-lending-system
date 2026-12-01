#include <gtest/gtest.h>

#include <stdexcept>

#include "ReturnRecord.h"

TEST(ReturnRecord, GoodReturnNeedsNoDescription)
{
    const ReturnRecord record(Date(2026, 11, 24), ReturnCondition::Good);
    EXPECT_EQ(record.getReturnDate(), Date(2026, 11, 24));
    EXPECT_EQ(record.getCondition(), ReturnCondition::Good);
    EXPECT_EQ(record.getDamageDescription(), "");
    EXPECT_FALSE(record.requiresMaintenance());
}

// Any kind of damage must come with a description.
TEST(ReturnRecord, DamagedReturnRequiresDescription)
{
    const Date today(2026, 11, 24);
    EXPECT_THROW(ReturnRecord(today, ReturnCondition::MinorDamage), std::runtime_error);
    EXPECT_THROW(ReturnRecord(today, ReturnCondition::MajorDamage), std::runtime_error);
    EXPECT_THROW(ReturnRecord(today, ReturnCondition::MissingParts), std::runtime_error);
}

TEST(ReturnRecord, DamagedReturnRequiresMaintenance)
{
    const ReturnRecord record(Date(2026, 11, 24), ReturnCondition::MinorDamage, "Cracked lens cap");
    EXPECT_EQ(record.getDamageDescription(), "Cracked lens cap");
    EXPECT_TRUE(record.requiresMaintenance());
}

TEST(ReturnRecord, DamagedReturnRejectsBlankDescription)
{
    const Date today(2026, 11, 24);
    EXPECT_THROW(ReturnRecord(today, ReturnCondition::MinorDamage, " "), std::runtime_error);
    EXPECT_THROW(ReturnRecord(today, ReturnCondition::MajorDamage, " \t"), std::runtime_error);
    EXPECT_THROW(ReturnRecord(today, ReturnCondition::MissingParts, "\r\n"), std::runtime_error);
    EXPECT_THROW(ReturnRecord(today, ReturnCondition::MissingParts, "\v\f"), std::runtime_error);
}

#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

#include "Date.h"

TEST(Date, StoresYearMonthDay)
{
    const Date date(2026, 11, 19);
    EXPECT_EQ(date.getYear(), 2026);
    EXPECT_EQ(date.getMonth(), 11);
    EXPECT_EQ(date.getDay(), 19);
}

// Dates that do not exist must throw.
TEST(Date, RejectsImpossibleDates)
{
    EXPECT_THROW(Date(2026, 13, 1), std::runtime_error);
    EXPECT_THROW(Date(2026, 1, 32), std::runtime_error);
    EXPECT_THROW(Date(2026, 4, 31), std::runtime_error);
    EXPECT_THROW(Date(2026, 2, 29), std::runtime_error);
    EXPECT_THROW(Date(2100, 2, 29), std::runtime_error);
    EXPECT_NO_THROW(Date(2028, 2, 29));
    EXPECT_NO_THROW(Date(2000, 2, 29));
}

TEST(Date, ComparesChronologically)
{
    EXPECT_TRUE(Date(2026, 11, 9) < Date(2026, 11, 10));
    EXPECT_TRUE(Date(2026, 12, 31) < Date(2027, 1, 1));
    EXPECT_TRUE(Date(2026, 11, 10) > Date(2026, 11, 9));
    EXPECT_TRUE(Date(2026, 11, 9) == Date(2026, 11, 9));
    EXPECT_FALSE(Date(2026, 11, 9) < Date(2026, 11, 9));
}

// Adding days must carry over into the next month or year, including Feb 29.
TEST(Date, AddDaysRollsOver)
{
    EXPECT_EQ(Date(2026, 11, 2).addDays(7), Date(2026, 11, 9));
    EXPECT_EQ(Date(2026, 1, 28).addDays(7), Date(2026, 2, 4));
    EXPECT_EQ(Date(2026, 12, 28).addDays(7), Date(2027, 1, 4));
    EXPECT_EQ(Date(2028, 2, 28).addDays(1), Date(2028, 2, 29));
    EXPECT_EQ(Date(2027, 2, 28).addDays(1), Date(2027, 3, 1));
}

TEST(Date, AddDaysRejectsNegativeDays)
{
    EXPECT_THROW(Date(2026, 11, 2).addDays(-1), std::runtime_error);
}

TEST(Date, AddDaysRejectsYearOverflow)
{
    const int lastYear = std::numeric_limits<int>::max();
    const Date lastDate(lastYear, 12, 31);
    EXPECT_EQ(Date(lastYear, 12, 30).addDays(1), lastDate);
    EXPECT_THROW(lastDate.addDays(1), std::overflow_error);
}

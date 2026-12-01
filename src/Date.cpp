#include "Date.h"

#include <limits>
#include <stdexcept>
#include <string>
#include <tuple>

namespace
{

// Leap years: every 4th year, except every 100th, except every 400th.
bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int year, int month)
{
    static const int kDaysPerMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
    {
        return 29;
    }
    return kDaysPerMonth[month - 1];
}

}

Date::Date(int year, int month, int day)
    : year_(year), month_(month), day_(day)
{
    // Check the month first so daysInMonth never gets a bad month.
    if (year < 1 || month < 1 || month > 12 || day < 1 || day > daysInMonth(year, month))
    {
        throw std::runtime_error("Invalid date: " + std::to_string(year) + "-"
            + std::to_string(month) + "-" + std::to_string(day));
    }
}

int Date::getYear() const
{
    return year_;
}

int Date::getMonth() const
{
    return month_;
}

int Date::getDay() const
{
    return day_;
}

Date Date::addDays(int days) const
{
    if (days < 0)
    {
        throw std::runtime_error("Cannot add a negative number of days");
    }

    // Move forward one day at a time, rolling over month and year ends.
    int year = year_;
    int month = month_;
    int day = day_;
    for (int i = 0; i < days; ++i)
    {
        ++day;
        if (day > daysInMonth(year, month))
        {
            day = 1;
            ++month;
            if (month > 12)
            {
                if (year == std::numeric_limits<int>::max())
                {
                    throw std::overflow_error("Resulting date exceeds the maximum year");
                }

                month = 1;
                ++year;
            }
        }
    }
    return Date(year, month, day);
}

bool Date::operator==(const Date& other) const
{
    return std::tie(year_, month_, day_) == std::tie(other.year_, other.month_, other.day_);
}

bool Date::operator<(const Date& other) const
{
    // Compare year, then month, then day.
    return std::tie(year_, month_, day_) < std::tie(other.year_, other.month_, other.day_);
}

bool Date::operator>(const Date& other) const
{
    return other < *this;
}

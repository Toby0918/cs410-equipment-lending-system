#pragma once

// A calendar date (year, month, day) with no time of day.
class Date
{
public:
    // Throws std::runtime_error if the date does not exist (for example Feb 30).
    Date(int year, int month, int day);

    int getYear() const;
    int getMonth() const;
    int getDay() const;

    // Returns the date that is `days` days later.
    // Throws std::runtime_error if days is negative and std::overflow_error
    // if the resulting year cannot be represented.
    Date addDays(int days) const;

    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;

private:
    int year_;
    int month_;
    int day_;
};

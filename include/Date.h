#pragma once
#include <string>
#include <ctime>

// Lightweight calendar date with real day-arithmetic (via mktime/difftime).
// The library keeps a simulated "current date" so due dates and overdue
// fines behave like a real system without requiring the demo to be run
// across multiple real days.
class Date {
public:
    int day, month, year;

    Date(int d = 1, int m = 1, int y = 2026);

    Date addDays(int days) const;
    int daysBetween(const Date &other) const; // other - *this, in days

    bool operator<(const Date &other) const;
    bool operator>(const Date &other) const;
    bool operator==(const Date &other) const;
    bool operator<=(const Date &other) const;
    bool operator>=(const Date &other) const;

    std::string toString() const;
    static Date fromString(const std::string &s); // "DD-MM-YYYY"

private:
    std::time_t toTimeT() const;
};

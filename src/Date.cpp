#include "Date.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}

std::time_t Date::toTimeT() const {
    std::tm t{};
    t.tm_mday = day;
    t.tm_mon = month - 1;
    t.tm_year = year - 1900;
    t.tm_hour = 12; // noon avoids DST edge-case off-by-one errors
    return std::mktime(&t);
}

Date Date::addDays(int days) const {
    std::time_t base = toTimeT();
    base += static_cast<std::time_t>(days) * 24 * 60 * 60;
    std::tm *result = std::localtime(&base);
    return Date(result->tm_mday, result->tm_mon + 1, result->tm_year + 1900);
}

int Date::daysBetween(const Date &other) const {
    std::time_t t1 = toTimeT();
    std::time_t t2 = other.toTimeT();
    double diffSeconds = std::difftime(t2, t1);
    return static_cast<int>(diffSeconds / (60 * 60 * 24) + (diffSeconds >= 0 ? 0.5 : -0.5));
}

bool Date::operator<(const Date &other) const { return toTimeT() < other.toTimeT(); }
bool Date::operator>(const Date &other) const { return toTimeT() > other.toTimeT(); }
bool Date::operator==(const Date &other) const {
    return day == other.day && month == other.month && year == other.year;
}
bool Date::operator<=(const Date &other) const { return *this < other || *this == other; }
bool Date::operator>=(const Date &other) const { return *this > other || *this == other; }

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << day << "-"
        << std::setfill('0') << std::setw(2) << month << "-" << year;
    return oss.str();
}

Date Date::fromString(const std::string &s) {
    int d, m, y;
    char sep1, sep2;
    std::istringstream iss(s);
    iss >> d >> sep1 >> m >> sep2 >> y;
    if (iss.fail()) throw std::invalid_argument("Malformed date string: " + s);
    return Date(d, m, y);
}

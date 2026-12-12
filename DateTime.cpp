#include "DateTime.hpp"
#include "Errors.hpp"
#include <ctime>
#include <iomanip>
#include <sstream>

int daysInMonth(int year, int month) {
    if (month == 2) {
        bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        return leap ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
    return 31;
}

bool isValid(const Date& d) {
    if (d.year < 2000 || d.year > 2100) return false;
    if (d.month < 1 || d.month > 12) return false;
    return d.day >= 1 && d.day <= daysInMonth(d.year, d.month);
}

bool isValid(const Time& t) {
    return t.hour >= 0 && t.hour <= 23 && t.minute >= 0 && t.minute <= 59;
}

bool operator<(const Date& a, const Date& b) {
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    return a.day < b.day;
}

bool operator==(const Date& a, const Date& b) {
    return a.year == b.year && a.month == b.month && a.day == b.day;
}

bool operator<(const Time& a, const Time& b) {
    if (a.hour != b.hour) return a.hour < b.hour;
    return a.minute < b.minute;
}

std::ostream& operator<<(std::ostream& out, const Date& d) {
    char oldFill = out.fill('0');
    out << d.year << '-' << std::setw(2) << d.month << '-' << std::setw(2) << d.day;
    out.fill(oldFill);
    return out;
}

std::ostream& operator<<(std::ostream& out, const Time& t) {
    if (t.hour < 10) out << '0';
    out << t.hour << ':';
    if (t.minute < 10) out << '0';
    out << t.minute;
    return out;
}

Date parseDate(const std::string& text) {
    std::istringstream in(text);
    Date d;
    char dash1 = 0, dash2 = 0;
    std::string rest;

    if (!(in >> d.day >> dash1 >> d.month >> dash2 >> d.year) || dash1 != '-' || dash2 != '-' || (in >> rest)) {
        throw InputError("дата должна быть в формате ДД-ММ-ГГГГ, например 09-12-2026");
    }
    if (!isValid(d)) {
        throw InputError("такой даты не существует");
    }
    return d;
}

Time parseTime(const std::string& text) {
    std::istringstream in(text);
    Time t;
    char colon = 0;
    std::string rest;
    if (!(in >> t.hour >> colon >> t.minute) || colon != ':' || (in >> rest)) {
        throw InputError("время должно быть в формате ЧЧ:ММ, например 09:30");
    }
    if (!isValid(t)) {
        throw InputError("такого времени не существует");
    }
    return t;
}

Date nextDay(const Date& d) {
    Date next = d;
    next.day++;
    if (next.day > daysInMonth(next.year, next.month)) {
        next.day = 1;
        next.month++;
        if (next.month > 12) {
            next.month = 1;
            next.year++;
        }
    }
    return next;
}

Date today() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    Date d;
    d.year = local->tm_year + 1900;
    d.month = local->tm_mon + 1;
    d.day = local->tm_mday;
    return d;
}

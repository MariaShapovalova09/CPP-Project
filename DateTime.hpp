#pragma once
#include <ostream>
#include <string>

struct Date {
    int year = 2000;
    int month = 1;
    int day = 1;
};

struct Time {
    int hour = 0;
    int minute = 0;
};

int daysInMonth(int year, int month);
bool isValid(const Date& d);
bool isValid(const Time& t);

bool operator<(const Date& a, const Date& b);
bool operator==(const Date& a, const Date& b);
bool operator<(const Time& a, const Time& b);

std::ostream& operator<<(std::ostream& out, const Date& d);
std::ostream& operator<<(std::ostream& out, const Time& t);

Date parseDate(const std::string& text);
Time parseTime(const std::string& text);

Date nextDay(const Date& d);
Date today();
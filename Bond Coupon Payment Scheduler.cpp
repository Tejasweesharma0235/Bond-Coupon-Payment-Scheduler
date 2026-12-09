#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>

using namespace std;

// Date is stored as year, month and day.
struct Date {
    int year, month, day;
};

bool leapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int monthDays(int year, int month) {
    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && leapYear(year)) return 29;
    return days[month];
}

Date readDate(const string& s) {
    if (s.length() != 10 || s[4] != '-' || s[7] != '-')
        throw invalid_argument("Date format must be YYYY-MM-DD.");

    Date d;
    d.year = stoi(s.substr(0, 4));
    d.month = stoi(s.substr(5, 2));
    d.day = stoi(s.substr(8, 2));

    if (d.year < 1900 || d.month < 1 || d.month > 12 ||
        d.day < 1 || d.day > monthDays(d.year, d.month))
        throw invalid_argument("Invalid date.");

    return d;
}

string dateText(const Date& d) {
    string s = to_string(d.year) + "-";
    if (d.month < 10) s += "0";
    s += to_string(d.month) + "-";
    if (d.day < 10) s += "0";
    s += to_string(d.day);
    return s;
}

// Converts a date to a day number for date subtraction.
long long dayNumber(int y, int m, int d) {
    if (m <= 2) y--;
    int era = (y >= 0 ? y : y - 399) / 400;
    unsigned yoe = static_cast<unsigned>(y - era * 400);
    unsigned mp = static_cast<unsigned>(m + (m > 2 ? -3 : 9));
    unsigned doy = (153 * mp + 2) / 5 + d - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return static_cast<long long>(era) * 146097 + doe;
}

int daysBetween(const Date& a, const Date& b) {
    return static_cast<int>(dayNumber(b.year, b.month, b.day) -
                            dayNumber(a.year, a.month, a.day));
}

Date addMonths(Date d, int months) {
    int total = d.year * 12 + d.month - 1 + months;
    d.year = total / 12;
    d.month = total % 12 + 1;
    if (d.day > monthDays(d.year, d.month))
        d.day = monthDays(d.year, d.month);
    return d;
}

bool notAfter(const Date& a, const Date& b) {
    return dayNumber(a.year, a.month, a.day) <=
           dayNumber(b.year, b.month, b.day);
}

// Required Bond structure.
struct Bond {
    int id;
    string issuer;
    double faceValue;
    double couponRate;
    string issueDate;
    string maturityDate;
};

struct CouponPayment {
    string date;
    int days;
    double amount;
};

int main()
{
    
}
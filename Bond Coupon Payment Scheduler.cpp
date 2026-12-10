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

// Scheduler class.
class Scheduler {
private:
    const double MAX_FACE_VALUE = 10000000.0;
    const int DAYS_IN_YEAR = 365;

    void validateBond(const Bond& b) const {
        if (b.id <= 0 || b.issuer.empty())
            throw invalid_argument("Invalid bond ID or issuer.");
        if (b.faceValue <= 0 || b.faceValue > MAX_FACE_VALUE)
            throw invalid_argument("Face value must be between 0 and 10000000.");
        if (b.couponRate < 0 || b.couponRate > 100)
            throw invalid_argument("Coupon rate must be between 0 and 100.");

        Date issue = readDate(b.issueDate);
        Date maturity = readDate(b.maturityDate);
        if (!notAfter(issue, maturity))
            throw invalid_argument("Maturity date is before issue date.");
    }

    void validateFrequency(int frequency) const {
        if (frequency != 1 && frequency != 2 &&
            frequency != 4 && frequency != 12)
            throw invalid_argument("Frequency must be 1, 2, 4 or 12.");
    }

public:
    // Overload 1: annual schedule.
    int schedule(const Bond& b, CouponPayment payments[]) const {
        return schedule(b, 1, b.maturityDate, payments);
    }

    // Overload 2: schedule for selected frequency.
    int schedule(const Bond& b, int frequency,
                 CouponPayment payments[]) const {
        return schedule(b, frequency, b.maturityDate, payments);
    }

    // Overload 3: schedule up to a custom maturity date.
    int schedule(const Bond& b, int frequency, const string& endDate,
                 CouponPayment payments[]) const {
        validateBond(b);
        validateFrequency(frequency);

        Date issue = readDate(b.issueDate);
        Date end = readDate(endDate);
        if (!notAfter(issue, end) ||
            !notAfter(end, readDate(b.maturityDate)))
            throw invalid_argument("End date must be between issue and bond maturity.");

        int count = 0;
        int months = 12 / frequency;
        Date previous = issue;
        Date paymentDate = addMonths(issue, months);

        // Maximum capacity: 1200 payment records.
        while (notAfter(paymentDate, end)) {
            if (count >= 1200)
                throw runtime_error("Schedule is too long.");

            int periodDays = daysBetween(previous, paymentDate);
            double amount = b.faceValue * (b.couponRate / 100.0) *
                            periodDays / DAYS_IN_YEAR;

            payments[count].date = dateText(paymentDate);
            payments[count].days = periodDays;
            payments[count].amount = amount;
            count++;

            previous = paymentDate;
            paymentDate = addMonths(paymentDate, months);
        }
        return count;
    }

    // Constant member function: displays the schedule only.
    void printSchedule(const Bond& b, const CouponPayment payments[],
                       int count, int frequency) const {
        double total = 0;

        cout << "\n========== BOND COUPON PAYMENT SCHEDULE ==========\n";
        cout << "Bond ID       : " << b.id << '\n';
        cout << "Issuer        : " << b.issuer << '\n';
        cout << "Face Value    : Rs. " << fixed << setprecision(2)
             << b.faceValue << '\n';
        cout << "Coupon Rate   : " << b.couponRate << "%\n";
        cout << "Frequency     : " << frequency << " payment(s) per year\n";
        cout << "Day Count     : Actual/365 Fixed\n";
        cout << "--------------------------------------------------\n";
        cout << left << setw(16) << "Payment Date"
             << right << setw(10) << "Days"
             << setw(18) << "Amount (Rs.)\n";
        cout << "--------------------------------------------------\n";

        for (int i = 0; i < count; i++) {
            cout << left << setw(16) << payments[i].date
                 << right << setw(10) << payments[i].days
                 << setw(18) << payments[i].amount << '\n';
            total += payments[i].amount;
        }

        cout << "--------------------------------------------------\n";
        cout << "Number of payments: " << count << '\n';
        cout << "Total coupon amount: Rs. " << total << '\n';
        if (count == 0) cout << "No payment date falls before the selected end date.\n";
        cout << "==================================================\n";
    }
};

// CouponDesk class.
class CouponDesk {
private:
    Bond bonds[3];
    Scheduler scheduler;

    // Constant member function.
    void showBonds() const {
        cout << "\n--------------- AVAILABLE BONDS ---------------\n";
        for (int i = 0; i < 3; i++) {
            cout << "ID: " << bonds[i].id
                 << " | Issuer: " << bonds[i].issuer
                 << " | Face Value: Rs. " << bonds[i].faceValue
                 << " | Coupon: " << bonds[i].couponRate << "%"
                 << " | Maturity: " << bonds[i].maturityDate << '\n';
        }
        cout << "------------------------------------------------\n";
    }

    const Bond& findBond(int id) const {
        for (int i = 0; i < 3; i++)
            if (bonds[i].id == id) return bonds[i];
        throw out_of_range("Bond ID not found.");
    }

public:
    CouponDesk() {
        bonds[0] = {1, "Government of India", 100000, 7.25,
                    "2025-01-01", "2028-01-01"};
        bonds[1] = {2, "ABC Infrastructure Ltd.", 500000, 8.00,
                    "2025-04-01", "2027-04-01"};
        bonds[2] = {3, "XYZ Finance Ltd.", 250000, 6.50,
                    "2025-07-01", "2029-07-01"};
    }

    void run() {
        int choice = 0;

        cout << "\n============================================\n";
        cout << "       BOND COUPON PAYMENT SCHEDULER\n";
        cout << "============================================\n";

        do {
            cout << "\n1. Display all bonds\n";
            cout << "2. Annual coupon schedule\n";
            cout << "3. Schedule using frequency\n";
            cout << "4. Schedule with custom end date\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Please enter a number.\n";
                continue;
            }

            try {
                if (choice == 1) {
                    showBonds();
                } else if (choice >= 2 && choice <= 4) {
                    int id, frequency = 1;
                    string endDate;
                    CouponPayment payments[1200];

                    showBonds();
                    cout << "Enter Bond ID: ";
                    if (!(cin >> id))
                        throw invalid_argument("Bond ID must be a number.");

                    const Bond& b = findBond(id);
                    int count;

                    if (choice == 2) {
                        count = scheduler.schedule(b, payments);
                    } else if (choice == 3) {
                        cout << "Frequency (1=Annual, 2=Half-yearly, "
                                "4=Quarterly, 12=Monthly): ";
                        if (!(cin >> frequency))
                            throw invalid_argument("Frequency must be a number.");
                        count = scheduler.schedule(b, frequency, payments);
                    } else {
                        cout << "Frequency (1, 2, 4 or 12): ";
                        if (!(cin >> frequency))
                            throw invalid_argument("Frequency must be a number.");
                        cout << "Enter end date (YYYY-MM-DD): ";
                        cin >> endDate;
                        count = scheduler.schedule(b, frequency, endDate, payments);
                    }

                    scheduler.printSchedule(b, payments, count, frequency);
                } else if (choice == 5) {
                    cout << "Thank you for using the scheduler!\n";
                } else {
                    cout << "Choose an option from 1 to 5.\n";
                }
            } catch (const exception& e) {
                cout << "ERROR: " << e.what() << '\n';
            }

        } while (choice != 5);
    }
};

int main() {
    CouponDesk desk;
    desk.run();
    return 0;
}
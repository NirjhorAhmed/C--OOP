#include <iostream>
using namespace std;

class Date {
private:
    int day;
    int month;
    int year;

    // Helper function to check valid date
    bool isValid(int d, int m, int y) {
        if (y <= 0) return false;
        if (m < 1 || m > 12) return false;
        if (d < 1 || d > 31) return false;  // simplified, ignoring months with <31 days
        return true;
    }

public:
    // Default constructor
    Date() : day(1), month(1), year(1970) {}

    // Parameterized constructor
    Date(int d, int m, int y) {
        if (isValid(d, m, y)) {
            day = d;
            month = m;
            year = y;
        } else {
            day = 1;
            month = 1;
            year = 1970;
        }
    }

    // Copy constructor
    Date(const Date& obj) : day(obj.day), month(obj.month), year(obj.year) {}

    // Set date (with validation)
    void setDate(int d, int m, int y) {
        if (isValid(d, m, y)) {
            day = d;
            month = m;
            year = y;
        }
    }

    // Overload comparison operators
    bool operator>(const Date& obj) const {
        if (year != obj.year) return year > obj.year;
        if (month != obj.month) return month > obj.month;
        return day > obj.day;
    }

    bool operator<(const Date& obj) const {
        if (year != obj.year) return year < obj.year;
        if (month != obj.month) return month < obj.month;
        return day < obj.day;
    }

    bool operator==(const Date& obj) const {
        return day == obj.day && month == obj.month && year == obj.year;
    }

    // Overload << for printing
    friend ostream& operator<<(ostream& os, const Date& obj) {
        os << obj.day << "-" << obj.month << "-" << obj.year;
        return os;
    }

    // Overload >> for input
    friend istream& operator>>(istream& is, Date& obj) {
        is >> obj.day >> obj.month >> obj.year;
        if (!obj.isValid(obj.day, obj.month, obj.year)) {
            // Reset to default if invalid
            obj.day = 1;
            obj.month = 1;
            obj.year = 1970;
        }
        return is;
    }
};

int main() {
    Date today(26, 10, 2023);
    Date tomorrow(4, 10, 2023);
    Date error(32, 3, 1990);  // invalid date, should default to 1-1-1970

    if (today > tomorrow)
        cout << today << " is greater than " << tomorrow << endl;

    if (today < tomorrow)
        cout << today << " is less than " << tomorrow << endl;

    if (today == today)
        cout << today << " is same as " << today << endl;

    cout << "Error date: " << error << endl;

    // Example of reading date from user
    Date inputDate;
    cout << "Enter a date (day month year): ";
    cin >> inputDate;
    cout << "You entered: " << inputDate << endl;

    return 0;
}

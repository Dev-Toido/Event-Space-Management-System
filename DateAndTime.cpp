// A program to handle the date and time efficiently
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

class Date
{
private:
    int day, month, year;
    stringstream dformat; // only use for internal work
    bool isValid;
    string monthNames[12] = {"January", "Februay", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
    int monthDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    string oridinalRepresentation(int n)
    {
        string str;
        if (n % 10 == 1 && (!(n % 100 == 11)))
        {
            return "st";
        }
        else if (n % 10 == 2 && (!(n % 100 == 12)))
        {
            return "nd";
        }
        else if (n % 10 == 3 && (!(n % 100 == 13)))
        {
            return "rd";
        }
        else
        {
            return "th";
        }
    }

public:
    Date()
    {
        day = 0;
        month = 0;
        year = 0;
    };
    Date(string d)
    {
        stringstream datestream(d);
        isValid = false;
        char de;
        datestream >> day >> de >> month >> de >> year;
        dateValidate();
    }
    void dateValidate()
    {
        if ((0 < month && month < 13) && (9999 > year && year > 0) && (0 < day && day <= monthDays[month - 1]))
        {
            isValid = true;
        }
        else
        {
            string d;
            char de;
            cout << "Please enter a valid date!!" << endl;
            cout << "Enter the Valid date in this specfic format (DD/MM/YYYY):- ";
            cin >> d;
            stringstream datestream(d);
            datestream >> day >> de >> month >> de >> year;
            dateValidate();
        }
    }
    void listFormats()
    {
        cout << "For example Day:15 Month:March Year:2007" << endl;
        cout << "Format 1: 15/03/2007" << endl;
        cout << "Format 2: 15th March, 2007." << endl;
    }
    string format1()
    {
        dformat.str("");
        dformat.clear();
        dformat << day << '/' << month << '/' << year;
        return dformat.str();
    }
    string format2()
    {
        dformat.str("");
        dformat.clear();
        dformat << day << oridinalRepresentation(day) << " " << monthNames[month - 1] << ", " << year << '.';
        return dformat.str();
    }
    void operator+=(int pdays)
    {
        day += pdays;
        while (day > monthDays[month - 1])
        {
            month += 1;
            while (month > 12)
            {
                year += 1;
                month -= 12;
            }
            day -= monthDays[month - 1];
        }
    }
    bool operator>(Date &dd)
    {
        if (year > dd.year)
        {
            return true;
        }
        else if (year == dd.year)
        {
            if (month > dd.month)
            {
                return true;
            }
            else if (month == dd.month)
            {
                if (day > dd.day)
                {
                    return true;
                }
            }
        }
        return false;
    }
    bool operator<(Date &dd)
    {
        if (year < dd.year)
        {
            return true;
        }
        else if (year == dd.year)
        {
            if (month < dd.month)
            {
                return true;
            }
            else if (month == dd.month)
            {
                if (day < dd.day)
                {
                    return true;
                }
            }
        }
        return false;
    }
    bool operator==(Date &dd)
    {
        if (year == dd.year && month == dd.month && year == dd.year)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    bool isLeap(int year)
    {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int operator-(Date &dd)
    {
        if (*this == dd)
            return 0;

        int d1, d2, m1, m2, y1, y2;
        // Ensure d1/m1/y1 is the earlier date
        if (*this > dd)
        {
            d1 = dd.day, m1 = dd.month - 1, y1 = dd.year;
            d2 = this->day, m2 = this->month - 1, y2 = this->year;
        }
        else
        {
            d1 = this->day, m1 = this->month - 1, y1 = this->year;
            d2 = dd.day, m2 = dd.month - 1, y2 = dd.year;
        }

        int totalDays = 0;

        if (y1 == y2)
        {
            if (m1 == m2)
                return d2 - d1;
            // Same year, different months
            totalDays += ((m1 == 1 && isLeap(y1)) ? 29 : monthDays[m1]) - d1;
            for (int i = m1 + 1; i < m2; i++)
                totalDays += (i == 1 && isLeap(y1)) ? 29 : monthDays[i];
            totalDays += d2;
        }
        else
        {
            // 1. Remaining days in the first year
            totalDays += ((m1 == 1 && isLeap(y1)) ? 29 : monthDays[m1]) - d1;
            for (int i = m1 + 1; i < 12; i++)
                totalDays += (i == 1 && isLeap(y1)) ? 29 : monthDays[i];

            // 2. Full years in between
            for (int y = y1 + 1; y < y2; y++)
                totalDays += isLeap(y) ? 366 : 365;

            // 3. Days passed in the final year
            for (int i = 0; i < m2; i++)
                totalDays += (i == 1 && isLeap(y2)) ? 29 : monthDays[i];
            totalDays += d2;
        }

        return totalDays;
    }
};

int main()
{
    string date1 = "16/12/2004";
    string date2 = "15/03/2007";
    Date d1(date1), d2(date2);
    int diff;
    // // cout << "Enter the Valid date in this specfic format (DD/MM/YYYY):- ";
    // // cin >> d;

    cout << d1.format1() << endl;
    cout << d1.format2() << endl;

    int n;
    cout << "Enter the number of days to add: ";
    cin >> n;
    //d1 += n;
    diff = d1 - d2;
    cout << (d1 < d2) << endl;
    cout << (d1 > d2) << endl;
    cout << (d1 == d2) << endl;
    cout << diff << endl;
    cout << d1.format1() << endl;
    cout << d1.format2() << endl;

    return 0;
}
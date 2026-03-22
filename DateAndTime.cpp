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
    Date(string d)
    {
        stringstream datestream(d);
        isValid = false;
        char de;
        datestream >> day >> de >> month >> de >> year;
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        {
            monthDays[1] = 29;
        }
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
        dformat << day << '/' << month << '/' << year << endl;
        return dformat.str();
    }
    string format2()
    {
        dformat<<day<<oridinalRepresentation(day)<<" "<<monthDays[month]<<", "<<year<<'.'<<endl;
        return dformat.str();
    }
};

int main()
{
    string d;
    cout << "Enter the Valid date in this specfic format (DD/MM/YYYY):- ";
    cin >> d;
    Date d1(d);
    cout<<d1.format1()<<endl;
    cout<<d1.format2()<<endl;
    return 0;
}
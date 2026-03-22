#include <sstream>
#include <string>
#include <iostream>
using namespace std;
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
int main()
{
    int s;
    cin >> s;
    cout << s << oridinalRepresentation(s);
    return 0;
}
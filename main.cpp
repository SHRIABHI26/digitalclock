#include <iostream>
#include <ctime>
#include <thread>
#include <chrono>
#include <iomanip>
#include <string>

using namespace std;

// Function to get day name
string getDayName(int day) {
    const string days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
    return days[day];
}

// Function to get month name
string getMonthName(int month) {
    const string months[] = {"January", "February", "March", "April", "May", "June",
                           "July", "August", "September", "October", "November", "December"};
    return months[month];
}

// Function to calculate days in month
int daysInMonth(int month, int year) {
    if (month == 1) { // February
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
            return 29;
        else
            return 28;
    }
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return days[month];
}

// Function to get first day of month (0=Sunday, 1=Monday, etc.)
int getFirstDayOfMonth(int month, int year) {
    tm time_in = {};
    time_in.tm_year = year - 1900;
    time_in.tm_mon = month;
    time_in.tm_mday = 1;
    mktime(&time_in);
    return time_in.tm_wday;
}

// Function to display calendar
void displayCalendar(int year, int month) {
    cout << "╔═════════════════════════════════════╗" << endl;
    cout << "║             " << getMonthName(month) << " " << year << "              ║" << endl;
    cout << "╠═══╦═══╦═══╦═══╦═══╦═══╦═══╦═══╦═══╣" << endl;
    cout << "║SUN║MON║TUE║WED║THU║FRI║SAT║   ║   ║" << endl;
    cout << "╠═══╬═══╬═══╬═══╬═══╬═══╬═══╬═══╬═══╣" << endl;

    int firstDay = getFirstDayOfMonth(month, year);
    int daysInMonthCount = daysInMonth(month, year);

    int day = 1;
    for (int week = 0; week < 6; ++week) {
        cout << "║";
        for (int weekday = 0; weekday < 7; ++weekday) {
            if (week == 0 && weekday < firstDay) {
                cout << "   ║";
            } else if (day <= daysInMonthCount) {
                cout << setw(3) << day << "║";
                ++day;
            } else {
                cout << "   ║";
            }
        }
        cout << "   ║   ║" << endl; // Extra columns for alignment
        if (week < 5) {
            cout << "╠═══╬═══╬═══╬═══╬═══╬═══╬═══╬═══╬═══╣" << endl;
        }
    }
    cout << "╚═══╩═══╩═══╩═══╩═══╩═══╩═══╩═══╩═══╝" << endl;
}

// Function to get time in different timezone (offset in hours)
string getTimeInTimezone(double offset_hours) {
    time_t now = time(0);
    now += static_cast<int>(offset_hours * 3600); // Add offset in seconds
    tm *t = gmtime(&now);

    char buffer[9];
    snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
    return string(buffer);
}

int main() {
    while (true) {
        system("clear"); // use "cls" on Windows

        time_t now = time(0);
        tm *t = localtime(&now);

        // Display date
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║               DIGITAL CLOCK                  ║" << endl;
        cout << "╠══════════════════════════════════════════════╣" << endl;
        cout << "║ " << getDayName(t->tm_wday) << ", " << getMonthName(t->tm_mon) << " "
             << t->tm_mday << ", " << (1900 + t->tm_year) << "                      ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl << endl;

        // Display local time
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║                 LOCAL TIME                   ║" << endl;
        cout << "╠══════════════════════════════════════════════╣" << endl;
        cout << "║                ";
        cout << (t->tm_hour < 10 ? "0" : "") << t->tm_hour << ":"
             << (t->tm_min < 10 ? "0" : "") << t->tm_min << ":"
             << (t->tm_sec < 10 ? "0" : "") << t->tm_sec;
        cout << "                 ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl << endl;

        // Display calendar
        displayCalendar(1900 + t->tm_year, t->tm_mon);
        cout << endl;

        // World Clock
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║                 WORLD CLOCK                  ║" << endl;
        cout << "╠══════════════════════════════════════════════╣" << endl;
        cout << "║ India (IST)     : " << getTimeInTimezone(5.5) << "                   ║" << endl;
        cout << "║ New York (EST)  : " << getTimeInTimezone(-5) << "                   ║" << endl;
        cout << "║ London (GMT)    : " << getTimeInTimezone(0) << "                   ║" << endl;
        cout << "║ Tokyo (JST)     : " << getTimeInTimezone(9) << "                   ║" << endl;
        cout << "║ Beijing (CST)   : " << getTimeInTimezone(8) << "                   ║" << endl;
        cout << "║ Sydney (AEST)   : " << getTimeInTimezone(10) << "                   ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        this_thread::sleep_for(chrono::seconds(1));
    }

    return 0;
}

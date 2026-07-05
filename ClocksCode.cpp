/*
    Description:
    This program displays a 12-hour and 24-hour clock
    simultaneously and allows for user input.
*/

#include <iostream>
#include <string>
#include <cstddef>

using namespace std;

// Formats a number as two digits
string twoDigitString(unsigned int number) {
    string result;

    if (number < 10) {
        result = "0" + to_string(number);
    }
    else {
        result = to_string(number);
    }

    return result;
}

// Repeats a character a certain number of times
string nCharString(size_t n, char c) {
    string result = "";

    for (size_t i = 0; i < n; ++i) {
        result += c;
    }

    return result;
}

// Adds one hour
void addOneHour(int& hour) {
    hour++;

    if (hour > 23) {
        hour = 0;
    }
}

// Adds one minute
void addOneMinute(int& hour, int& minute) {
    minute++;

    if (minute > 59) {
        minute = 0;
        addOneHour(hour);
    }
}

// Adds one second
void addOneSecond(int& hour, int& minute, int& second) {
    second++;

    if (second > 59) {
        second = 0;
        addOneMinute(hour, minute);
    }
}

// Prints the time in 24-hour format
void print24HourTime(int hour, int minute, int second) {
    cout << twoDigitString(hour) << ":";
    cout << twoDigitString(minute) << ":";
    cout << twoDigitString(second);
}

// Prints the time in 12-hour format
void print12HourTime(int hour, int minute, int second) {
    int hour12;
    string period;

    if (hour == 0) {
        hour12 = 12;
        period = "AM";
    }
    else if (hour < 12) {
        hour12 = hour;
        period = "AM";
    }
    else if (hour == 12) {
        hour12 = 12;
        period = "PM";
    }
    else {
        hour12 = hour - 12;
        period = "PM";
    }

    cout << twoDigitString(hour12) << ":";
    cout << twoDigitString(minute) << ":";
    cout << twoDigitString(second) << " " << period;
}

// Displays both clocks
void displayClocks(int hour, int minute, int second) {
    cout << nCharString(26, '*') << "    " << nCharString(26, '*') << endl;

    cout << "*     12-Hour Clock      *    ";
    cout << "*      24-Hour Clock     *" << endl;

    cout << "*       ";
    print12HourTime(hour, minute, second);
    cout << "      *    *        ";
    print24HourTime(hour, minute, second);
    cout << "        *" << endl;

    cout << nCharString(26, '*') << "    " << nCharString(26, '*') << endl;
}

// Displays menu
void printMenu() {
    cout << endl;
    cout << nCharString(26, '*') << endl;
    cout << "* 1 - Add One Hour       *" << endl;
    cout << "* 2 - Add One Minute     *" << endl;
    cout << "* 3 - Add One Second     *" << endl;
    cout << "* 4 - Exit Program       *" << endl;
    cout << nCharString(26, '*') << endl;
    cout << "Enter your choice: ";
}

// Processes the user's menu choice
void processMenuChoice(int choice, int& hour, int& minute, int& second) {
    switch (choice) {
    case 1:
        addOneHour(hour);
        break;

    case 2:
        addOneMinute(hour, minute);
        break;

    case 3:
        addOneSecond(hour, minute, second);
        break;

    case 4:
        cout << "Exiting program." << endl;
        break;

    default:
        cout << "Invalid choice. Please enter 1, 2, 3, or 4." << endl;
        break;
    }
}

int main() {
    int hour;
    int minute;
    int second;
    int choice = 0;

    // Gets starting time from user
    cout << "Enter hour in 24-hour format: ";
    cin >> hour;

    cout << "Enter minute: ";
    cin >> minute;

    cout << "Enter second: ";
    cin >> second;

    // Main loop controls the program
    while (choice != 4) {
        cout << endl;

        displayClocks(hour, minute, second);
        printMenu();

        cin >> choice;

        processMenuChoice(choice, hour, minute, second);
    }

    return 0;
}
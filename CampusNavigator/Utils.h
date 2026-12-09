// Utils.h - small helper functions and constants used by all modules.
// Contains: input helpers (safe reading), string helpers, date/time helpers.
#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <cctype>
#include <ctime>
using namespace std;

// ---------- Project constants ----------
const int MAX_LOCATIONS = 100;   // maximum buildings on the map
const int MAX_EVENTS    = 200;   // maximum events
const int WALK_SPEED    = 80;    // walking speed in metres per minute
const int INF           = 1000000000; // "infinite" distance for Dijkstra

// ---------- String helpers ----------
inline string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] - 'A' + 'a';
    return s;
}

inline string trim(const string& s) {
    size_t b = 0, e = s.size();
    while (b < e && isspace((unsigned char)s[b])) b++;
    while (e > b && isspace((unsigned char)s[e - 1])) e--;
    return s.substr(b, e - b);
}

// true if the text contains only digits (and is not too long)
inline bool isNumber(const string& s) {
    if (s.empty() || s.size() > 9) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

// A name must not be empty, not too long, must not contain '|'
// (we use '|' as separator in the data file) and must not be only digits.
inline bool isValidName(const string& name) {
    if (name.empty() || name.size() > 30) return false;
    for (size_t i = 0; i < name.size(); i++)
        if (name[i] == '|') return false;
    if (isNumber(name)) return false;
    return true;
}

// Splits a line by a delimiter. Returns the number of parts.
inline int splitLine(const string& line, char delim, string parts[], int maxParts) {
    int count = 0;
    string current = "";
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == delim && count < maxParts - 1) {
            parts[count++] = current;
            current = "";
        } else {
            current += line[i];
        }
    }
    parts[count++] = current;
    return count;
}

// ---------- Safe input helpers ----------
inline string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {          // input finished (Ctrl+Z / Ctrl+D)
        cout << "\nInput ended. Exiting program.\n";
        exit(0);
    }
    return trim(line);
}

// Keeps asking until the user enters a whole number between minV and maxV.
inline int readInt(const string& prompt, int minV, int maxV) {
    while (true) {
        string s = readLine(prompt);
        if (isNumber(s)) {
            int v = atoi(s.c_str());
            if (v >= minV && v <= maxV) return v;
        }
        cout << "  Invalid input. Please enter a number from " << minV << " to " << maxV << ".\n";
    }
}

inline bool askYesNo(const string& prompt) {
    while (true) {
        string s = toLower(readLine(prompt + " (y/n): "));
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no") return false;
        cout << "  Please type y or n.\n";
    }
}

// ---------- Date and time helpers ----------
// Date is stored as an integer YYYYMMDD (example 20261205)
// Time is stored as an integer HHMM     (example 1430)
inline bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

inline int daysInMonth(int y, int m) {
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeapYear(y)) return 29;
    return days[m - 1];
}

// Accepts text like 2026-12-05
inline bool parseDate(const string& s, int& date) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    string ys = s.substr(0, 4), ms = s.substr(5, 2), ds = s.substr(8, 2);
    if (!isNumber(ys) || !isNumber(ms) || !isNumber(ds)) return false;
    int y = atoi(ys.c_str()), m = atoi(ms.c_str()), d = atoi(ds.c_str());
    if (y < 2000 || y > 2100 || m < 1 || m > 12) return false;
    if (d < 1 || d > daysInMonth(y, m)) return false;
    date = y * 10000 + m * 100 + d;
    return true;
}

// Accepts text like 14:30 (24 hour clock)
inline bool parseTime(const string& s, int& timeHHMM) {
    if (s.size() != 5 || s[2] != ':') return false;
    string hs = s.substr(0, 2), ms = s.substr(3, 2);
    if (!isNumber(hs) || !isNumber(ms)) return false;
    int h = atoi(hs.c_str()), m = atoi(ms.c_str());
    if (h > 23 || m > 59) return false;
    timeHHMM = h * 100 + m;
    return true;
}

inline string formatDate(int date) {
    ostringstream o;
    o << setfill('0') << setw(4) << date / 10000 << "-"
      << setw(2) << (date / 100) % 100 << "-" << setw(2) << date % 100;
    return o.str();
}

inline string formatTime(int timeHHMM) {
    ostringstream o;
    o << setfill('0') << setw(2) << timeHHMM / 100 << ":" << setw(2) << timeHHMM % 100;
    return o.str();
}

// Key used to order events: bigger key = later in time.
inline long long makeKey(int date, int timeHHMM) {
    return date * 10000LL + timeHHMM;
}

// Converts a date and time to "minutes" so two moments can be subtracted.
inline long long toMinutes(int date, int timeHHMM) {
    int y = date / 10000, m = (date / 100) % 100, d = date % 100;
    if (m <= 2) { y--; m += 12; }
    long long days = 365LL * y + y / 4 - y / 100 + y / 400 + (153 * (m - 3) + 2) / 5 + d;
    return days * 1440 + (timeHHMM / 100) * 60 + (timeHHMM % 100);
}

inline string formatDuration(long long minutes) {
    if (minutes < 0) minutes = -minutes;
    long long d = minutes / 1440, h = (minutes % 1440) / 60, m = minutes % 60;
    ostringstream o;
    if (d > 0) o << d << " day(s) ";
    if (h > 0 || d > 0) o << h << " hour(s) ";
    o << m << " minute(s)";
    return o.str();
}

inline void getSystemDateTime(int& date, int& timeHHMM) {
    time_t raw = time(NULL);
    struct tm* t = localtime(&raw);
    date = (t->tm_year + 1900) * 10000 + (t->tm_mon + 1) * 100 + t->tm_mday;
    timeHHMM = t->tm_hour * 100 + t->tm_min;
}

#endif

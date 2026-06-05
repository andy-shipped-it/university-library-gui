#ifndef DATE_UTIL_H
#define DATE_UTIL_H

#include <iomanip>
#include <sstream>
#include <string>
#include <chrono>

// Get current date as "YYYY-MM-DD"
inline std::string getCurrentDate() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm* tm = std::localtime(&t);

    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d");
    return oss.str();
}

// Parse "YYYY-MM-DD" to std::tm
inline std::tm parseDate(const std::string& dateStr) {
    std::tm tm = {};
    std::istringstream ss(dateStr);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    return tm;
}

// Add N days to a std::tm
inline std::tm addDays(std::tm date, int days) {
    std::time_t t = std::mktime(&date);
    t += days * 24 * 60 * 60;
    return *std::localtime(&t);
}

// Compare two dates
// Returns: -1 if a < b, 0 if a == b, 1 if a > b
inline int compareDates(const std::tm& a, const std::tm& b) {
    std::time_t ta = std::mktime(const_cast<std::tm*>(&a));
    std::time_t tb = std::mktime(const_cast<std::tm*>(&b));
    if (ta < tb) return -1;
    if (ta > tb) return 1;
    return 0;
}

#endif

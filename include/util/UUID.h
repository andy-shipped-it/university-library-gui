#ifndef UUID_UTIL_H
#define UUID_UTIL_H

#include <string>
#include <random>
#include <sstream>
#include <iomanip>

inline std::string generateUUID() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);
    std::stringstream ss;
    for (int i = 0; i < 32; ++i) {
        ss << std::hex << std::setw(1) << dis(gen);
    }
    return ss.str();
}

#endif

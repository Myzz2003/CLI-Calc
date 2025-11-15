#pragma once
#ifndef UCONV_H
#define UCONV_H

#include <map>
#include <string>
#include <stdexcept>
#include <cmath>

const std::map<std::string, double> ALLWED_UNITS_MAP ={ \
    {"Byte", 1}, \
    {"KiB", 1024}, \
    {"MiB", 1024 * 1024}, \
    {"GiB", 1024 * 1024 * 1024}, \
    {"TiB", 1024LL * 1024 * 1024 * 1024}, \
    {"KB", 1000}, \
    {"MB", 1000 * 1000}, \
    {"GB", 1000 * 1000 * 1000}, \
    {"TB", 1000LL * 1000 * 1000 * 1000}, \
    {"B", pow(10,9)}, \
    {"M", pow(10,6)}, \
    {"K", pow(10,3)} \
};

template<typename T>
T unit_convert(const std::string& u1, const std::string& u2, T& value) {
    if (ALLWED_UNITS_MAP.find(u1) == ALLWED_UNITS_MAP.end()) {
        throw std::invalid_argument("Unit '" + u1 + "' is not supported for conversion.");
    }
    if (ALLWED_UNITS_MAP.find(u2) == ALLWED_UNITS_MAP.end()) {
        throw std::invalid_argument("Unit '" + u2 + "' is not supported for conversion.");
    }
    T base_value = value * ALLWED_UNITS_MAP.at(u1);
    T converted_value = base_value / ALLWED_UNITS_MAP.at(u2);
    return converted_value;
}

#endif // UCONV_H
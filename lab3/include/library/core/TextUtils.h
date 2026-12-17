#pragma once

#include <algorithm>
#include <cctype>
#include <string>

namespace library::text {

inline std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char symbol) {
        return static_cast<char>(std::tolower(symbol));
    });
    return value;
}

inline bool containsIgnoreCase(const std::string& haystack, const std::string& needle) {
    if (needle.empty()) {
        return true;
    }
    return toLower(haystack).find(toLower(needle)) != std::string::npos;
}

inline bool equalsIgnoreCase(const std::string& left, const std::string& right) {
    return toLower(left) == toLower(right);
}

} // namespace library::text

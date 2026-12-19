#pragma once

#include <stdexcept>
#include <string>

namespace generic {

class GraphException : public std::runtime_error {
public:
    explicit GraphException(const std::string& message)
        : std::runtime_error(message) {}
};

} // namespace generic

#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidDateException : public LibraryException {
public:
    explicit InvalidDateException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

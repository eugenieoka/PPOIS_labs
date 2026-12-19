#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidIsbnException : public LibraryException {
public:
    explicit InvalidIsbnException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

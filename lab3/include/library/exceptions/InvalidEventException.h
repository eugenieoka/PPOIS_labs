#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidEventException : public LibraryException {
public:
    explicit InvalidEventException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

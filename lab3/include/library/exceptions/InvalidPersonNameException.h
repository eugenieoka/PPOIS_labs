#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidPersonNameException : public LibraryException {
public:
    explicit InvalidPersonNameException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

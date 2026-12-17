#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidAddressException : public LibraryException {
public:
    explicit InvalidAddressException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

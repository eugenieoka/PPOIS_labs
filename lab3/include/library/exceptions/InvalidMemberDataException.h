#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidMemberDataException : public LibraryException {
public:
    explicit InvalidMemberDataException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

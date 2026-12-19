#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidLoanStateException : public LibraryException {
public:
    explicit InvalidLoanStateException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

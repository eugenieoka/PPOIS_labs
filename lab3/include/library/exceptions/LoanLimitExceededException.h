#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class LoanLimitExceededException : public LibraryException {
public:
    explicit LoanLimitExceededException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

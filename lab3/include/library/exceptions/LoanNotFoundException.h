#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class LoanNotFoundException : public LibraryException {
public:
    explicit LoanNotFoundException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

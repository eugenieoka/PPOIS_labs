#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InsufficientPaymentException : public LibraryException {
public:
    explicit InsufficientPaymentException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

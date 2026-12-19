#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidReviewException : public LibraryException {
public:
    explicit InvalidReviewException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

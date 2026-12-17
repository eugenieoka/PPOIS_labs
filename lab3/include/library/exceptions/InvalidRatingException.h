#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidRatingException : public LibraryException {
public:
    explicit InvalidRatingException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

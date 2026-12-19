#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class ReservationException : public LibraryException {
public:
    explicit ReservationException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

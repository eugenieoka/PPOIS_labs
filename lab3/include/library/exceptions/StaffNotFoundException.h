#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class StaffNotFoundException : public LibraryException {
public:
    explicit StaffNotFoundException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

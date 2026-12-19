#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidStaffDataException : public LibraryException {
public:
    explicit InvalidStaffDataException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

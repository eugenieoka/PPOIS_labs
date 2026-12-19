#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidInventoryDataException : public LibraryException {
public:
    explicit InvalidInventoryDataException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

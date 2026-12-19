#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class ItemNotAvailableException : public LibraryException {
public:
    explicit ItemNotAvailableException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

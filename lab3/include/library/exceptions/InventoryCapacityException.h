#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InventoryCapacityException : public LibraryException {
public:
    explicit InventoryCapacityException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

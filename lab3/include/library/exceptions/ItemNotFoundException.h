#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class ItemNotFoundException : public LibraryException {
public:
    explicit ItemNotFoundException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

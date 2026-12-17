#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidCatalogItemException : public LibraryException {
public:
    explicit InvalidCatalogItemException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

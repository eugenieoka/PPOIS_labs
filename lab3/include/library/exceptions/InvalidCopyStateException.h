#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidCopyStateException : public LibraryException {
public:
    explicit InvalidCopyStateException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

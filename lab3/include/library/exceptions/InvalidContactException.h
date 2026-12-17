#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidContactException : public LibraryException {
public:
    explicit InvalidContactException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

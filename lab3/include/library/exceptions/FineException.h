#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class FineException : public LibraryException {
public:
    explicit FineException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

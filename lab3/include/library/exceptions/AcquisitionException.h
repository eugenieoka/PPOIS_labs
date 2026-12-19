#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class AcquisitionException : public LibraryException {
public:
    explicit AcquisitionException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

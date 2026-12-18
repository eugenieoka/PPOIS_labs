#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidReportException : public LibraryException {
public:
    explicit InvalidReportException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

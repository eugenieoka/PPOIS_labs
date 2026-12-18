#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class NotificationException : public LibraryException {
public:
    explicit NotificationException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

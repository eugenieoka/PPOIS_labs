#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class MemberNotFoundException : public LibraryException {
public:
    explicit MemberNotFoundException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

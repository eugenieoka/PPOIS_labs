#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class MemberSuspendedException : public LibraryException {
public:
    explicit MemberSuspendedException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

#pragma once

#include "library/exceptions/LibraryException.h"

#include <string>

namespace library {

class InvalidMoneyException : public LibraryException {
public:
    explicit InvalidMoneyException(const std::string& message)
        : LibraryException(message) {}
};

} // namespace library

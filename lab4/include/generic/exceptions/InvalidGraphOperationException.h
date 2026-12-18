#pragma once

#include "generic/exceptions/GraphException.h"

#include <string>

namespace generic {

class InvalidGraphOperationException : public GraphException {
public:
    explicit InvalidGraphOperationException(const std::string& message)
        : GraphException(message) {}
};

} // namespace generic

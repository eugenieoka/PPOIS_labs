#pragma once

#include "generic/exceptions/GraphException.h"

#include <string>

namespace generic {

class EdgeNotFoundException : public GraphException {
public:
    explicit EdgeNotFoundException(const std::string& message)
        : GraphException(message) {}
};

} // namespace generic

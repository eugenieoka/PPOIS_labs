#pragma once

#include "generic/exceptions/GraphException.h"

#include <string>

namespace generic {

class VertexAlreadyExistsException : public GraphException {
public:
    explicit VertexAlreadyExistsException(const std::string& message)
        : GraphException(message) {}
};

} // namespace generic

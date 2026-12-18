#pragma once

#include "generic/exceptions/GraphException.h"

#include <string>

namespace generic {

class VertexNotFoundException : public GraphException {
public:
    explicit VertexNotFoundException(const std::string& message)
        : GraphException(message) {}
};

} // namespace generic

#include "library/catalog/Genre.h"

#include "library/core/TextUtils.h"
#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {

Genre::Genre(std::string code, std::string name, std::string description)
    : code_(std::move(code)), name_(std::move(name)), description_(std::move(description)) {
    if (code_.empty()) {
        throw InvalidCatalogItemException("Genre code must not be empty");
    }
    if (name_.empty()) {
        throw InvalidCatalogItemException("Genre name must not be empty");
    }
}

bool Genre::matches(const std::string& query) const {
    return text::containsIgnoreCase(code_, query) || text::containsIgnoreCase(name_, query);
}

std::string Genre::label() const {
    return code_ + " - " + name_;
}

} // namespace library

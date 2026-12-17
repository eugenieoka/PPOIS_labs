#include "library/catalog/Author.h"

#include "library/core/TextUtils.h"
#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {

Author::Author(int64_t authorId, PersonName name, std::string biography, std::string country)
    : authorId_(authorId),
      name_(std::move(name)),
      biography_(std::move(biography)),
      country_(std::move(country)) {
    if (authorId_ <= 0) {
        throw InvalidCatalogItemException("Author id must be positive");
    }
    if (country_.empty()) {
        throw InvalidCatalogItemException("Author country must not be empty");
    }
}

bool Author::matches(const std::string& query) const {
    const std::string fullName = name_.fullName();
    return text::containsIgnoreCase(fullName, query) || text::containsIgnoreCase(country_, query);
}

std::string Author::summary() const {
    return name_.fullName() + " (" + country_ + ")";
}

bool Author::isForeignFor(const std::string& country) const {
    return !text::equalsIgnoreCase(country_, country);
}

} // namespace library

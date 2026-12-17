#include "library/catalog/CatalogItem.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {

CatalogItem::CatalogItem(int64_t itemId, std::string title, std::shared_ptr<Publisher> publisher,
                         Genre genre, int publicationYear, std::string language,
                         Money replacementPrice)
    : itemId_(itemId),
      title_(std::move(title)),
      publisher_(std::move(publisher)),
      genre_(std::move(genre)),
      publicationYear_(publicationYear),
      language_(std::move(language)),
      replacementPrice_(std::move(replacementPrice)) {
    if (itemId_ <= 0) {
        throw InvalidCatalogItemException("Catalog item id must be positive");
    }
    if (title_.empty() || language_.empty()) {
        throw InvalidCatalogItemException("Catalog item requires title and language");
    }
    if (!publisher_) {
        throw InvalidCatalogItemException("Catalog item requires a publisher");
    }
    if (publicationYear_ < constants::kMinCatalogYear ||
        publicationYear_ > constants::kMaxCatalogYear) {
        throw InvalidCatalogItemException("Publication year is out of supported range");
    }
    if (replacementPrice_.isNegative()) {
        throw InvalidCatalogItemException("Replacement price must not be negative");
    }
}

bool CatalogItem::isDigital() const noexcept {
    return false;
}

bool CatalogItem::matchesAuthor(const std::string&) const {
    return false;
}

std::string CatalogItem::citation() const {
    return title_ + ". " + publisher_->name() + ", " + std::to_string(publicationYear_) + ".";
}

std::string CatalogItem::summary() const {
    return title_ + " [" + itemType() + ", " + std::to_string(publicationYear_) + "]";
}

int CatalogItem::ageInYears(int currentYear) const {
    if (currentYear < publicationYear_) {
        throw InvalidCatalogItemException("Current year precedes publication year");
    }
    return currentYear - publicationYear_;
}

Money CatalogItem::replacementFee(double multiplier) const {
    if (multiplier < 0.0) {
        throw InvalidCatalogItemException("Replacement fee multiplier must not be negative");
    }
    return replacementPrice_.multiply(multiplier);
}

} // namespace library

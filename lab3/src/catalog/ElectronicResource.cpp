#include "library/catalog/ElectronicResource.h"

#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {

ElectronicResource::ElectronicResource(int64_t itemId, std::string title,
                                       std::shared_ptr<Publisher> publisher, Genre genre,
                                       int publicationYear, std::string language,
                                       Money replacementPrice, std::string resourceUrl,
                                       std::string fileFormat, double sizeMb, int licenseCount)
    : CatalogItem(itemId, std::move(title), std::move(publisher), std::move(genre),
                  publicationYear, std::move(language), std::move(replacementPrice)),
      resourceUrl_(std::move(resourceUrl)),
      fileFormat_(std::move(fileFormat)),
      sizeMb_(sizeMb),
      licenseCount_(licenseCount) {
    if (resourceUrl_.rfind("http://", 0) != 0 && resourceUrl_.rfind("https://", 0) != 0) {
        throw InvalidCatalogItemException("Electronic resource URL must use HTTP or HTTPS");
    }
    if (fileFormat_.empty() || sizeMb_ <= 0.0 || licenseCount_ <= 0) {
        throw InvalidCatalogItemException("Electronic resource metadata is invalid");
    }
}

bool ElectronicResource::isDigital() const noexcept {
    return true;
}

bool ElectronicResource::canProvide(int concurrentUses) const noexcept {
    return concurrentUses >= 0 && concurrentUses < licenseCount_;
}

std::string ElectronicResource::itemType() const {
    return "ElectronicResource";
}

std::string ElectronicResource::summary() const {
    return CatalogItem::summary() + ", " + fileFormat_;
}

} // namespace library

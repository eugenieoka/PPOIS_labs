#include "library/catalog/RareBook.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {

RareBook::RareBook(int64_t itemId, ISBN isbn, std::string title, std::shared_ptr<Publisher> publisher,
                   Genre genre, int publicationYear, std::string language,
                   Money replacementPrice, int pages, int edition, std::string binding,
                   Money estimatedValue, bool insuranceRequired, std::string restorationNotes)
    : Book(itemId, std::move(isbn), std::move(title), std::move(publisher), std::move(genre),
           publicationYear, std::move(language), std::move(replacementPrice), pages, edition,
           std::move(binding)),
      estimatedValue_(std::move(estimatedValue)),
      insuranceRequired_(insuranceRequired),
      restorationNotes_(std::move(restorationNotes)) {
    if (estimatedValue_.isNegative()) {
        throw InvalidCatalogItemException("Rare book estimated value must not be negative");
    }
}

Money RareBook::insurancePremium() const {
    if (!insuranceRequired_) {
        return Money(0.0, estimatedValue_.currency());
    }
    return estimatedValue_.multiply(constants::kRareBookInsuranceRate);
}

bool RareBook::requiresSpecialHandling() const noexcept {
    return insuranceRequired_ || !restorationNotes_.empty();
}

std::string RareBook::itemType() const {
    return "RareBook";
}

std::string RareBook::summary() const {
    return Book::summary() + ", value " + estimatedValue_.format();
}

} // namespace library

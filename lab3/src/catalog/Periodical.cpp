#include "library/catalog/Periodical.h"

#include "library/Constants.h"
#include "library/core/TextUtils.h"
#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {
namespace {

int intervalForFrequency(const std::string& frequency) {
    if (text::equalsIgnoreCase(frequency, "Daily")) {
        return constants::kDaysPerDailyIssue;
    }
    if (text::equalsIgnoreCase(frequency, "Weekly")) {
        return constants::kDaysPerWeek;
    }
    if (text::equalsIgnoreCase(frequency, "Monthly")) {
        return constants::kDaysPerMonth;
    }
    if (text::equalsIgnoreCase(frequency, "Quarterly")) {
        return constants::kDaysPerQuarter;
    }
    if (text::equalsIgnoreCase(frequency, "Annual")) {
        return constants::kDaysPerYear;
    }
    throw InvalidCatalogItemException("Unsupported periodical frequency: " + frequency);
}

} // namespace

Periodical::Periodical(int64_t itemId, std::string title, std::shared_ptr<Publisher> publisher,
                       Genre genre, int publicationYear, std::string language,
                       Money replacementPrice, int issueNumber, std::string frequency,
                       LibraryDate issueDate)
    : CatalogItem(itemId, std::move(title), std::move(publisher), std::move(genre),
                  publicationYear, std::move(language), std::move(replacementPrice)),
      issueNumber_(issueNumber),
      frequency_(std::move(frequency)),
      issueDate_(issueDate) {
    if (issueNumber_ <= 0) {
        throw InvalidCatalogItemException("Periodical issue number must be positive");
    }
    static_cast<void>(intervalForFrequency(frequency_));
}

LibraryDate Periodical::nextIssueDate() const {
    return issueDate_.addDays(intervalForFrequency(frequency_));
}

bool Periodical::isCurrent(const LibraryDate& today) const noexcept {
    return !today.isAfter(nextIssueDate());
}

std::string Periodical::itemType() const {
    return "Periodical";
}

std::string Periodical::summary() const {
    return CatalogItem::summary() + ", issue " + std::to_string(issueNumber_);
}

} // namespace library

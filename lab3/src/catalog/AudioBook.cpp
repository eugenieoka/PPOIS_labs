#include "library/catalog/AudioBook.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {

AudioBook::AudioBook(int64_t itemId, ISBN isbn, std::string title,
                     std::shared_ptr<Publisher> publisher, Genre genre, int publicationYear,
                     std::string language, Money replacementPrice, int pages, int edition,
                     std::string binding, int durationMinutes, std::string narrator,
                     std::string mediaFormat)
    : Book(itemId, std::move(isbn), std::move(title), std::move(publisher), std::move(genre),
           publicationYear, std::move(language), std::move(replacementPrice), pages, edition,
           std::move(binding)),
      durationMinutes_(durationMinutes),
      narrator_(std::move(narrator)),
      mediaFormat_(std::move(mediaFormat)) {
    if (durationMinutes_ <= 0) {
        throw InvalidCatalogItemException("Audio book duration must be positive");
    }
    if (narrator_.empty() || mediaFormat_.empty()) {
        throw InvalidCatalogItemException("Audio book requires narrator and media format");
    }
}

double AudioBook::listeningHours() const noexcept {
    return static_cast<double>(durationMinutes_) / constants::kMinutesPerHour;
}

bool AudioBook::isLongListen() const noexcept {
    return durationMinutes_ > constants::kLongAudioMinutes;
}

std::string AudioBook::itemType() const {
    return "AudioBook";
}

std::string AudioBook::summary() const {
    return Book::summary() + ", narrated by " + narrator_;
}

} // namespace library

#pragma once

#include <string>

#include "library/catalog/Book.h"

namespace library {

class AudioBook : public Book {
public:
    AudioBook(int64_t itemId, ISBN isbn, std::string title, std::shared_ptr<Publisher> publisher,
              Genre genre, int publicationYear, std::string language, Money replacementPrice,
              int pages, int edition, std::string binding, int durationMinutes,
              std::string narrator, std::string mediaFormat);

    [[nodiscard]] int durationMinutes() const noexcept { return durationMinutes_; }
    [[nodiscard]] const std::string& narrator() const noexcept { return narrator_; }
    [[nodiscard]] const std::string& mediaFormat() const noexcept { return mediaFormat_; }

    [[nodiscard]] double listeningHours() const noexcept;
    [[nodiscard]] bool isLongListen() const noexcept;
    [[nodiscard]] std::string itemType() const override;
    [[nodiscard]] std::string summary() const override;

private:
    int durationMinutes_ = 0;
    std::string narrator_;
    std::string mediaFormat_;
};

} // namespace library

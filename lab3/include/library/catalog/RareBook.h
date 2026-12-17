#pragma once

#include <string>

#include "library/catalog/Book.h"

namespace library {

class RareBook : public Book {
public:
    RareBook(int64_t itemId, ISBN isbn, std::string title, std::shared_ptr<Publisher> publisher,
             Genre genre, int publicationYear, std::string language, Money replacementPrice,
             int pages, int edition, std::string binding, Money estimatedValue,
             bool insuranceRequired, std::string restorationNotes);

    [[nodiscard]] const Money& estimatedValue() const noexcept { return estimatedValue_; }
    [[nodiscard]] bool insuranceRequired() const noexcept { return insuranceRequired_; }
    [[nodiscard]] const std::string& restorationNotes() const noexcept { return restorationNotes_; }

    [[nodiscard]] Money insurancePremium() const;
    [[nodiscard]] bool requiresSpecialHandling() const noexcept;
    [[nodiscard]] std::string itemType() const override;
    [[nodiscard]] std::string summary() const override;

private:
    Money estimatedValue_;
    bool insuranceRequired_ = false;
    std::string restorationNotes_;
};

} // namespace library

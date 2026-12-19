#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "library/catalog/Genre.h"
#include "library/catalog/Publisher.h"
#include "library/core/Money.h"

namespace library {

class CatalogItem {
public:
    CatalogItem(int64_t itemId, std::string title, std::shared_ptr<Publisher> publisher,
                Genre genre, int publicationYear, std::string language, Money replacementPrice);
    virtual ~CatalogItem() = default;

    [[nodiscard]] int64_t itemId() const noexcept { return itemId_; }
    [[nodiscard]] const std::string& title() const noexcept { return title_; }
    [[nodiscard]] const std::shared_ptr<Publisher>& publisher() const noexcept { return publisher_; }
    [[nodiscard]] const Genre& genre() const noexcept { return genre_; }
    [[nodiscard]] int publicationYear() const noexcept { return publicationYear_; }
    [[nodiscard]] const std::string& language() const noexcept { return language_; }
    [[nodiscard]] const Money& replacementPrice() const noexcept { return replacementPrice_; }

    [[nodiscard]] virtual std::string itemType() const = 0;
    [[nodiscard]] virtual bool isDigital() const noexcept;
    [[nodiscard]] virtual bool matchesAuthor(const std::string& query) const;
    [[nodiscard]] virtual std::string citation() const;
    [[nodiscard]] virtual std::string summary() const;
    [[nodiscard]] int ageInYears(int currentYear) const;
    [[nodiscard]] Money replacementFee(double multiplier) const;

private:
    int64_t itemId_ = 0;
    std::string title_;
    std::shared_ptr<Publisher> publisher_;
    Genre genre_;
    int publicationYear_ = 0;
    std::string language_;
    Money replacementPrice_;
};

} // namespace library

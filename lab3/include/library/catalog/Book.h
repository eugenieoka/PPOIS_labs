#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/catalog/Author.h"
#include "library/catalog/CatalogItem.h"
#include "library/core/ISBN.h"

namespace library {

class Book : public CatalogItem {
public:
    Book(int64_t itemId, ISBN isbn, std::string title, std::shared_ptr<Publisher> publisher,
         Genre genre, int publicationYear, std::string language, Money replacementPrice,
         int pages, int edition, std::string binding);

    [[nodiscard]] const ISBN& isbn() const noexcept { return isbn_; }
    [[nodiscard]] const std::vector<std::shared_ptr<Author>>& authors() const noexcept {
        return authors_;
    }
    [[nodiscard]] int pages() const noexcept { return pages_; }
    [[nodiscard]] int edition() const noexcept { return edition_; }
    [[nodiscard]] const std::string& binding() const noexcept { return binding_; }

    void addAuthor(std::shared_ptr<Author> author);
    [[nodiscard]] std::shared_ptr<Author> primaryAuthor() const;
    [[nodiscard]] std::string authorNames() const;
    [[nodiscard]] bool matchesAuthor(const std::string& query) const override;
    [[nodiscard]] std::string itemType() const override;
    [[nodiscard]] std::string citation() const override;

private:
    ISBN isbn_;
    std::vector<std::shared_ptr<Author>> authors_;
    int pages_ = 0;
    int edition_ = 0;
    std::string binding_;
};

} // namespace library

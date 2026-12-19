#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/catalog/CatalogItem.h"
#include "library/catalog/SearchCriteria.h"

namespace library {

class LibraryCatalog {
public:
    void addItem(std::shared_ptr<CatalogItem> item);
    void removeItem(int64_t itemId);
    [[nodiscard]] std::shared_ptr<CatalogItem> findById(int64_t itemId) const;
    [[nodiscard]] std::vector<std::shared_ptr<CatalogItem>> findByTitle(
        const std::string& query) const;
    [[nodiscard]] std::vector<std::shared_ptr<CatalogItem>> findByAuthor(
        const std::string& query) const;
    [[nodiscard]] std::shared_ptr<CatalogItem> findByIsbn(const std::string& isbnValue) const;
    [[nodiscard]] std::vector<std::shared_ptr<CatalogItem>> search(
        const SearchCriteria& criteria) const;
    [[nodiscard]] std::size_t countByType(const std::string& itemType) const;
    [[nodiscard]] std::size_t totalItems() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<CatalogItem>>& items() const noexcept {
        return items_;
    }
    void clear() noexcept;

private:
    std::vector<std::shared_ptr<CatalogItem>> items_;
};

} // namespace library

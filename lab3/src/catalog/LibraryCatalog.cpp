#include "library/catalog/LibraryCatalog.h"

#include "library/catalog/Book.h"
#include "library/core/ISBN.h"
#include "library/core/TextUtils.h"
#include "library/exceptions/InvalidCatalogItemException.h"
#include "library/exceptions/ItemNotFoundException.h"

#include <utility>

namespace library {

void LibraryCatalog::addItem(std::shared_ptr<CatalogItem> item) {
    if (!item) {
        throw InvalidCatalogItemException("Catalog item must not be null");
    }
    for (const auto& existing : items_) {
        if (existing->itemId() == item->itemId()) {
            throw InvalidCatalogItemException("Catalog item id is already registered");
        }
    }
    items_.push_back(std::move(item));
}

void LibraryCatalog::removeItem(int64_t itemId) {
    for (auto iterator = items_.begin(); iterator != items_.end(); ++iterator) {
        if ((*iterator)->itemId() == itemId) {
            items_.erase(iterator);
            return;
        }
    }
    throw ItemNotFoundException("Catalog item not found: " + std::to_string(itemId));
}

std::shared_ptr<CatalogItem> LibraryCatalog::findById(int64_t itemId) const {
    for (const auto& item : items_) {
        if (item->itemId() == itemId) {
            return item;
        }
    }
    throw ItemNotFoundException("Catalog item not found: " + std::to_string(itemId));
}

std::vector<std::shared_ptr<CatalogItem>> LibraryCatalog::findByTitle(
    const std::string& query) const {
    std::vector<std::shared_ptr<CatalogItem>> matches;
    for (const auto& item : items_) {
        if (text::containsIgnoreCase(item->title(), query)) {
            matches.push_back(item);
        }
    }
    return matches;
}

std::vector<std::shared_ptr<CatalogItem>> LibraryCatalog::findByAuthor(
    const std::string& query) const {
    std::vector<std::shared_ptr<CatalogItem>> matches;
    for (const auto& item : items_) {
        if (item->matchesAuthor(query)) {
            matches.push_back(item);
        }
    }
    return matches;
}

std::shared_ptr<CatalogItem> LibraryCatalog::findByIsbn(const std::string& isbnValue) const {
    const ISBN target(isbnValue);
    for (const auto& item : items_) {
        const auto book = std::dynamic_pointer_cast<Book>(item);
        if (book && book->isbn() == target) {
            return item;
        }
    }
    throw ItemNotFoundException("Catalog item not found by ISBN: " + target.value());
}

std::vector<std::shared_ptr<CatalogItem>> LibraryCatalog::search(
    const SearchCriteria& criteria) const {
    std::vector<std::shared_ptr<CatalogItem>> matches;
    for (const auto& item : items_) {
        if (criteria.matches(*item)) {
            matches.push_back(item);
        }
    }
    return matches;
}

std::size_t LibraryCatalog::countByType(const std::string& itemType) const {
    std::size_t count = 0;
    for (const auto& item : items_) {
        if (item->itemType() == itemType) {
            ++count;
        }
    }
    return count;
}

std::size_t LibraryCatalog::totalItems() const noexcept {
    return items_.size();
}

void LibraryCatalog::clear() noexcept {
    items_.clear();
}

} // namespace library

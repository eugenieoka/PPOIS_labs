#include "library/inventory/InventoryRegistry.h"

#include "library/exceptions/InvalidInventoryDataException.h"
#include "library/exceptions/ItemNotFoundException.h"

#include <utility>

namespace library {

void InventoryRegistry::registerCopy(std::shared_ptr<BookCopy> copy) {
    if (!copy) {
        throw InvalidInventoryDataException("Copy must not be null");
    }
    for (const auto& existing : copies_) {
        if (existing->copyId() == copy->copyId() ||
            existing->inventoryNumber() == copy->inventoryNumber()) {
            throw InvalidInventoryDataException("Copy id or inventory number is already used");
        }
    }
    copies_.push_back(std::move(copy));
}

std::shared_ptr<BookCopy> InventoryRegistry::findCopy(int64_t copyId) const {
    for (const auto& copy : copies_) {
        if (copy->copyId() == copyId) {
            return copy;
        }
    }
    throw ItemNotFoundException("Copy not found: " + std::to_string(copyId));
}

std::shared_ptr<BookCopy> InventoryRegistry::findCopyByInventoryNumber(
    const std::string& inventoryNumber) const {
    for (const auto& copy : copies_) {
        if (copy->inventoryNumber() == inventoryNumber) {
            return copy;
        }
    }
    throw ItemNotFoundException("Copy not found by inventory number: " + inventoryNumber);
}

std::vector<std::shared_ptr<BookCopy>> InventoryRegistry::availableCopiesFor(
    int64_t itemId) const {
    std::vector<std::shared_ptr<BookCopy>> matches;
    for (const auto& copy : copies_) {
        if (copy->item()->itemId() == itemId && copy->isAvailable()) {
            matches.push_back(copy);
        }
    }
    return matches;
}

std::vector<std::shared_ptr<BookCopy>> InventoryRegistry::copiesByStatus(
    CopyStatus status) const {
    std::vector<std::shared_ptr<BookCopy>> matches;
    for (const auto& copy : copies_) {
        if (copy->status() == status) {
            matches.push_back(copy);
        }
    }
    return matches;
}

std::vector<std::shared_ptr<BookCopy>> InventoryRegistry::copiesByCondition(
    CopyCondition condition) const {
    std::vector<std::shared_ptr<BookCopy>> matches;
    for (const auto& copy : copies_) {
        if (copy->condition() == condition) {
            matches.push_back(copy);
        }
    }
    return matches;
}

void InventoryRegistry::relocateCopy(int64_t copyId, const std::string& shelfCode) {
    findCopy(copyId)->relocate(shelfCode);
}

void InventoryRegistry::markLost(int64_t copyId) {
    findCopy(copyId)->markLost();
}

std::size_t InventoryRegistry::countByStatus(CopyStatus status) const noexcept {
    return copiesByStatus(status).size();
}

std::size_t InventoryRegistry::totalCopies() const noexcept {
    return copies_.size();
}

void InventoryRegistry::clear() noexcept {
    copies_.clear();
}

} // namespace library

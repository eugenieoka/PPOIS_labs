#include "library/inventory/Shelf.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidCopyStateException.h"
#include "library/exceptions/InvalidInventoryDataException.h"
#include "library/exceptions/InventoryCapacityException.h"
#include "library/exceptions/ItemNotFoundException.h"

#include <algorithm>
#include <utility>

namespace library {

Shelf::Shelf(int64_t shelfId, std::string code, int capacity)
    : shelfId_(shelfId), code_(std::move(code)), capacity_(capacity) {
    if (shelfId_ <= 0 || code_.empty()) {
        throw InvalidInventoryDataException("Shelf requires positive id and non-empty code");
    }
    if (capacity_ < constants::kMinShelfCapacity) {
        throw InventoryCapacityException("Shelf capacity must be positive");
    }
}

int Shelf::freeSlots() const noexcept {
    return capacity_ - static_cast<int>(copyIds_.size());
}

bool Shelf::isFull() const noexcept {
    return freeSlots() <= 0;
}

bool Shelf::contains(int64_t copyId) const noexcept {
    return std::find(copyIds_.begin(), copyIds_.end(), copyId) != copyIds_.end();
}

void Shelf::placeCopy(int64_t copyId) {
    if (contains(copyId)) {
        throw InvalidCopyStateException("Copy is already on the shelf");
    }
    if (isFull()) {
        throw InventoryCapacityException("Shelf has no free slots");
    }
    copyIds_.push_back(copyId);
}

void Shelf::removeCopy(int64_t copyId) {
    const auto iterator = std::find(copyIds_.begin(), copyIds_.end(), copyId);
    if (iterator == copyIds_.end()) {
        throw ItemNotFoundException("Copy is not on the shelf: " + std::to_string(copyId));
    }
    copyIds_.erase(iterator);
}

} // namespace library

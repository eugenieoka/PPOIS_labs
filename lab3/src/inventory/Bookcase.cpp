#include "library/inventory/Bookcase.h"

#include "library/exceptions/InvalidInventoryDataException.h"
#include "library/exceptions/ItemNotFoundException.h"

#include <utility>

namespace library {

Bookcase::Bookcase(int64_t bookcaseId, std::string name)
    : bookcaseId_(bookcaseId), name_(std::move(name)) {
    if (bookcaseId_ <= 0 || name_.empty()) {
        throw InvalidInventoryDataException("Bookcase requires positive id and non-empty name");
    }
}

void Bookcase::addShelf(std::shared_ptr<Shelf> shelf) {
    if (!shelf) {
        throw InvalidInventoryDataException("Shelf must not be null");
    }
    for (const auto& existing : shelves_) {
        if (existing->shelfId() == shelf->shelfId()) {
            throw InvalidInventoryDataException("Shelf id is already registered");
        }
    }
    shelves_.push_back(std::move(shelf));
}

std::shared_ptr<Shelf> Bookcase::findShelfByCode(const std::string& code) const {
    for (const auto& shelf : shelves_) {
        if (shelf->code() == code) {
            return shelf;
        }
    }
    throw ItemNotFoundException("Shelf not found by code: " + code);
}

int Bookcase::totalCapacity() const noexcept {
    int total = 0;
    for (const auto& shelf : shelves_) {
        total += shelf->capacity();
    }
    return total;
}

int Bookcase::freeCapacity() const noexcept {
    int total = 0;
    for (const auto& shelf : shelves_) {
        total += shelf->freeSlots();
    }
    return total;
}

} // namespace library

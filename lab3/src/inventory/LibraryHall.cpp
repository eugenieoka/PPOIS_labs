#include "library/inventory/LibraryHall.h"

#include "library/exceptions/InvalidInventoryDataException.h"
#include "library/exceptions/ItemNotFoundException.h"

#include <utility>

namespace library {

LibraryHall::LibraryHall(int64_t hallId, std::string name) : hallId_(hallId), name_(std::move(name)) {
    if (hallId_ <= 0 || name_.empty()) {
        throw InvalidInventoryDataException("Hall requires positive id and non-empty name");
    }
}

void LibraryHall::addBookcase(std::shared_ptr<Bookcase> bookcase) {
    if (!bookcase) {
        throw InvalidInventoryDataException("Bookcase must not be null");
    }
    for (const auto& existing : bookcases_) {
        if (existing->bookcaseId() == bookcase->bookcaseId()) {
            throw InvalidInventoryDataException("Bookcase id is already registered");
        }
    }
    bookcases_.push_back(std::move(bookcase));
}

std::shared_ptr<Bookcase> LibraryHall::findBookcase(int64_t bookcaseId) const {
    for (const auto& bookcase : bookcases_) {
        if (bookcase->bookcaseId() == bookcaseId) {
            return bookcase;
        }
    }
    throw ItemNotFoundException("Bookcase not found: " + std::to_string(bookcaseId));
}

int LibraryHall::totalCapacity() const noexcept {
    int total = 0;
    for (const auto& bookcase : bookcases_) {
        total += bookcase->totalCapacity();
    }
    return total;
}

int LibraryHall::freeCapacity() const noexcept {
    int total = 0;
    for (const auto& bookcase : bookcases_) {
        total += bookcase->freeCapacity();
    }
    return total;
}

} // namespace library

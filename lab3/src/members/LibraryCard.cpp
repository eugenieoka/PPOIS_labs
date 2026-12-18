#include "library/members/LibraryCard.h"

#include "library/exceptions/InvalidMemberDataException.h"

#include <utility>

namespace library {

LibraryCard::LibraryCard(std::string cardNumber, int64_t memberId, LibraryDate issuedOn,
                         LibraryDate expiresOn)
    : cardNumber_(std::move(cardNumber)),
      memberId_(memberId),
      issuedOn_(issuedOn),
      expiresOn_(expiresOn) {
    if (cardNumber_.empty() || memberId_ <= 0) {
        throw InvalidMemberDataException("Library card requires number and positive member id");
    }
    if (!expiresOn_.isAfter(issuedOn_)) {
        throw InvalidMemberDataException("Card expiration must follow issue date");
    }
}

bool LibraryCard::isValidOn(const LibraryDate& date) const noexcept {
    return active_ && !date.isBefore(issuedOn_) && !date.isAfter(expiresOn_);
}

bool LibraryCard::isExpiredOn(const LibraryDate& date) const noexcept {
    return date.isAfter(expiresOn_);
}

void LibraryCard::renew(LibraryDate newExpiresOn) {
    if (!active_) {
        throw InvalidMemberDataException("Inactive card cannot be renewed");
    }
    if (!newExpiresOn.isAfter(expiresOn_)) {
        throw InvalidMemberDataException("New expiration must extend the current one");
    }
    expiresOn_ = newExpiresOn;
}

void LibraryCard::deactivate() noexcept {
    active_ = false;
}

void LibraryCard::activate() noexcept {
    active_ = true;
}

} // namespace library

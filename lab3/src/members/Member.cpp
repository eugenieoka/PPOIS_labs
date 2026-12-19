#include "library/members/Member.h"

#include "library/exceptions/InvalidMemberDataException.h"

#include <utility>

namespace library {

Member::Member(int64_t memberId, LibraryCard card, PersonName name, Address address,
               ContactInfo contact, LibraryDate registeredOn)
    : memberId_(memberId),
      card_(std::move(card)),
      name_(std::move(name)),
      address_(std::move(address)),
      contact_(std::move(contact)),
      registeredOn_(registeredOn) {
    if (memberId_ <= 0) {
        throw InvalidMemberDataException("Member id must be positive");
    }
    if (card_.memberId() != memberId_) {
        throw InvalidMemberDataException("Library card belongs to another member");
    }
}

Money Member::discountFine(const Money& fine) const {
    return fine;
}

bool Member::isActive() const noexcept {
    return status_ == MemberStatus::Active;
}

bool Member::canBorrowOn(const LibraryDate& today) const noexcept {
    return status_ == MemberStatus::Active && card_.isValidOn(today);
}

void Member::suspend() {
    if (status_ != MemberStatus::Active) {
        throw InvalidMemberDataException("Only an active member can be suspended");
    }
    status_ = MemberStatus::Suspended;
}

void Member::reinstate() {
    if (status_ != MemberStatus::Suspended) {
        throw InvalidMemberDataException("Only a suspended member can be reinstated");
    }
    status_ = MemberStatus::Active;
}

void Member::close() {
    if (status_ == MemberStatus::Closed) {
        throw InvalidMemberDataException("Member is already closed");
    }
    status_ = MemberStatus::Closed;
}

bool Member::expireCardIfNeeded(const LibraryDate& today) noexcept {
    if (status_ == MemberStatus::Active && card_.isExpiredOn(today)) {
        status_ = MemberStatus::Expired;
        return true;
    }
    return false;
}

void Member::renewCard(LibraryDate newExpiresOn) {
    if (status_ == MemberStatus::Closed) {
        throw InvalidMemberDataException("Closed membership cannot be renewed");
    }
    card_.renew(newExpiresOn);
    status_ = MemberStatus::Active;
}

void Member::updateContact(const ContactInfo& contact) {
    if (status_ == MemberStatus::Closed) {
        throw InvalidMemberDataException("Closed member contact cannot be updated");
    }
    contact_ = contact;
}

} // namespace library

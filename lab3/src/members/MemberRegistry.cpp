#include "library/members/MemberRegistry.h"

#include "library/exceptions/InvalidMemberDataException.h"
#include "library/exceptions/MemberNotFoundException.h"

#include <utility>

namespace library {

void MemberRegistry::registerMember(std::shared_ptr<Member> member) {
    if (!member) {
        throw InvalidMemberDataException("Member must not be null");
    }
    for (const auto& existing : members_) {
        const bool sameId = existing->memberId() == member->memberId();
        const bool sameCard = existing->card().cardNumber() == member->card().cardNumber();
        if (sameId || sameCard) {
            throw InvalidMemberDataException("Member id or card number is already registered");
        }
    }
    members_.push_back(std::move(member));
}

std::shared_ptr<Member> MemberRegistry::findById(int64_t memberId) const {
    for (const auto& member : members_) {
        if (member->memberId() == memberId) {
            return member;
        }
    }
    throw MemberNotFoundException("Member not found: " + std::to_string(memberId));
}

std::shared_ptr<Member> MemberRegistry::findByCardNumber(const std::string& cardNumber) const {
    for (const auto& member : members_) {
        if (member->card().cardNumber() == cardNumber) {
            return member;
        }
    }
    throw MemberNotFoundException("Member not found by card: " + cardNumber);
}

void MemberRegistry::suspendMember(int64_t memberId) {
    findById(memberId)->suspend();
}

void MemberRegistry::reinstateMember(int64_t memberId) {
    findById(memberId)->reinstate();
}

void MemberRegistry::closeMember(int64_t memberId) {
    findById(memberId)->close();
}

void MemberRegistry::renewCard(int64_t memberId, LibraryDate newExpiresOn) {
    findById(memberId)->renewCard(newExpiresOn);
}

std::vector<std::shared_ptr<Member>> MemberRegistry::activeMembers() const {
    std::vector<std::shared_ptr<Member>> active;
    for (const auto& member : members_) {
        if (member->isActive()) {
            active.push_back(member);
        }
    }
    return active;
}

std::size_t MemberRegistry::countByStatus(MemberStatus status) const noexcept {
    std::size_t count = 0;
    for (const auto& member : members_) {
        if (member->status() == status) {
            ++count;
        }
    }
    return count;
}

std::size_t MemberRegistry::totalMembers() const noexcept {
    return members_.size();
}

void MemberRegistry::clear() noexcept {
    members_.clear();
}

} // namespace library

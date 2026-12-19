#include "library/members/ChildMember.h"

#include "library/Constants.h"

#include <utility>

namespace library {

ChildMember::ChildMember(int64_t memberId, LibraryCard card, PersonName name, Address address,
                         ContactInfo contact, LibraryDate registeredOn, PersonName guardianName,
                         ContactInfo guardianContact)
    : Member(memberId, std::move(card), std::move(name), std::move(address), std::move(contact),
             registeredOn),
      guardianName_(std::move(guardianName)),
      guardianContact_(std::move(guardianContact)) {}

bool ChildMember::requiresGuardian() const noexcept {
    return true;
}

int ChildMember::borrowLimit() const noexcept {
    return constants::kChildBorrowLimit;
}

int ChildMember::loanDays() const noexcept {
    return constants::kChildLoanDays;
}

std::string ChildMember::membershipClass() const {
    return "Child";
}

} // namespace library

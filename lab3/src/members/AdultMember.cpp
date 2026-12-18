#include "library/members/AdultMember.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidMemberDataException.h"

#include <utility>

namespace library {

AdultMember::AdultMember(int64_t memberId, LibraryCard card, PersonName name, Address address,
                         ContactInfo contact, LibraryDate registeredOn, std::string occupation,
                         std::string employer)
    : Member(memberId, std::move(card), std::move(name), std::move(address), std::move(contact),
             registeredOn),
      occupation_(std::move(occupation)),
      employer_(std::move(employer)) {
    if (occupation_.empty()) {
        throw InvalidMemberDataException("Adult member occupation must not be empty");
    }
}

bool AdultMember::isEmployed() const noexcept {
    return !employer_.empty();
}

int AdultMember::borrowLimit() const noexcept {
    return constants::kAdultBorrowLimit;
}

int AdultMember::loanDays() const noexcept {
    return constants::kAdultLoanDays;
}

std::string AdultMember::membershipClass() const {
    return "Adult";
}

} // namespace library

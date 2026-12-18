#pragma once

#include "library/members/Member.h"

namespace library {

class ChildMember : public Member {
public:
    ChildMember(int64_t memberId, LibraryCard card, PersonName name, Address address,
                ContactInfo contact, LibraryDate registeredOn, PersonName guardianName,
                ContactInfo guardianContact);

    [[nodiscard]] const PersonName& guardianName() const noexcept { return guardianName_; }
    [[nodiscard]] const ContactInfo& guardianContact() const noexcept { return guardianContact_; }
    [[nodiscard]] bool requiresGuardian() const noexcept;

    [[nodiscard]] int borrowLimit() const noexcept override;
    [[nodiscard]] int loanDays() const noexcept override;
    [[nodiscard]] std::string membershipClass() const override;

private:
    PersonName guardianName_;
    ContactInfo guardianContact_;
};

} // namespace library

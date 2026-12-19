#pragma once

#include <string>

#include "library/members/Member.h"

namespace library {

class AdultMember : public Member {
public:
    AdultMember(int64_t memberId, LibraryCard card, PersonName name, Address address,
                ContactInfo contact, LibraryDate registeredOn, std::string occupation,
                std::string employer);

    [[nodiscard]] const std::string& occupation() const noexcept { return occupation_; }
    [[nodiscard]] const std::string& employer() const noexcept { return employer_; }
    [[nodiscard]] bool isEmployed() const noexcept;

    [[nodiscard]] int borrowLimit() const noexcept override;
    [[nodiscard]] int loanDays() const noexcept override;
    [[nodiscard]] std::string membershipClass() const override;

private:
    std::string occupation_;
    std::string employer_;
};

} // namespace library

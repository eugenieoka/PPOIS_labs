#pragma once

#include <cstdint>
#include <string>

#include "library/Enums.h"
#include "library/core/Address.h"
#include "library/core/ContactInfo.h"
#include "library/core/LibraryDate.h"
#include "library/core/Money.h"
#include "library/core/PersonName.h"
#include "library/members/LibraryCard.h"

namespace library {

class Member {
public:
    Member(int64_t memberId, LibraryCard card, PersonName name, Address address,
           ContactInfo contact, LibraryDate registeredOn);
    virtual ~Member() = default;

    [[nodiscard]] int64_t memberId() const noexcept { return memberId_; }
    [[nodiscard]] const LibraryCard& card() const noexcept { return card_; }
    [[nodiscard]] const PersonName& name() const noexcept { return name_; }
    [[nodiscard]] const Address& address() const noexcept { return address_; }
    [[nodiscard]] const ContactInfo& contact() const noexcept { return contact_; }
    [[nodiscard]] MemberStatus status() const noexcept { return status_; }
    [[nodiscard]] const LibraryDate& registeredOn() const noexcept { return registeredOn_; }

    [[nodiscard]] virtual int borrowLimit() const noexcept = 0;
    [[nodiscard]] virtual int loanDays() const noexcept = 0;
    [[nodiscard]] virtual std::string membershipClass() const = 0;
    [[nodiscard]] virtual Money discountFine(const Money& fine) const;

    [[nodiscard]] bool isActive() const noexcept;
    [[nodiscard]] bool canBorrowOn(const LibraryDate& today) const noexcept;
    void suspend();
    void reinstate();
    void close();
    [[nodiscard]] bool expireCardIfNeeded(const LibraryDate& today) noexcept;
    void renewCard(LibraryDate newExpiresOn);
    void updateContact(const ContactInfo& contact);

private:
    int64_t memberId_ = 0;
    LibraryCard card_;
    PersonName name_;
    Address address_;
    ContactInfo contact_;
    MemberStatus status_ = MemberStatus::Active;
    LibraryDate registeredOn_;
};

} // namespace library

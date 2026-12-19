#pragma once

#include <cstdint>
#include <string>

#include "library/core/Address.h"
#include "library/core/ContactInfo.h"

namespace library {

class Publisher {
public:
    Publisher(int64_t publisherId, std::string name, Address address, ContactInfo contact);

    [[nodiscard]] int64_t publisherId() const noexcept { return publisherId_; }
    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] const Address& address() const noexcept { return address_; }
    [[nodiscard]] const ContactInfo& contact() const noexcept { return contact_; }
    void updateContact(const ContactInfo& contact);
    [[nodiscard]] std::string label() const;

private:
    int64_t publisherId_ = 0;
    std::string name_;
    Address address_;
    ContactInfo contact_;
};

} // namespace library

#pragma once

#include <string>

namespace library {

class ContactInfo {
public:
    ContactInfo(std::string email, std::string phone);

    [[nodiscard]] const std::string& email() const noexcept { return email_; }
    [[nodiscard]] const std::string& phone() const noexcept { return phone_; }
    void updateEmail(const std::string& email);
    void updatePhone(const std::string& phone);
    [[nodiscard]] std::string maskedEmail() const;
    [[nodiscard]] bool equals(const ContactInfo& other) const noexcept;

private:
    std::string email_;
    std::string phone_;
};

} // namespace library

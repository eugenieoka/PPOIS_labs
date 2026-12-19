#include "library/core/ContactInfo.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidContactException.h"

#include <cctype>
#include <utility>

namespace library {
namespace {

bool hasWhitespace(const std::string& value) noexcept {
    for (const char symbol : value) {
        if (std::isspace(static_cast<unsigned char>(symbol)) != 0) {
            return true;
        }
    }
    return false;
}

bool isValidEmail(const std::string& email) noexcept {
    if (email.empty() || email.size() > static_cast<std::size_t>(constants::kMaxEmailLength)) {
        return false;
    }
    if (hasWhitespace(email)) {
        return false;
    }
    const std::size_t atPosition = email.find(constants::kAtSign);
    if (atPosition == std::string::npos || atPosition == 0 || atPosition + 1 >= email.size()) {
        return false;
    }
    if (email.find(constants::kAtSign, atPosition + 1) != std::string::npos) {
        return false;
    }
    const std::string domain = email.substr(atPosition + 1);
    const std::size_t dotPosition = domain.find(constants::kDotSign);
    return dotPosition != std::string::npos && dotPosition != 0 && dotPosition + 1 < domain.size();
}

int countDigits(const std::string& phone) noexcept {
    int digits = 0;
    for (const char symbol : phone) {
        if (std::isdigit(static_cast<unsigned char>(symbol)) != 0) {
            ++digits;
        }
    }
    return digits;
}

bool hasAllowedPhoneCharacters(const std::string& phone) noexcept {
    for (const char symbol : phone) {
        const bool allowedPunctuation =
            symbol == '+' || symbol == '-' || symbol == ' ' || symbol == '(' || symbol == ')';
        if (std::isdigit(static_cast<unsigned char>(symbol)) == 0 && !allowedPunctuation) {
            return false;
        }
    }
    return true;
}

bool isValidPhone(const std::string& phone) noexcept {
    if (!hasAllowedPhoneCharacters(phone)) {
        return false;
    }
    const int digits = countDigits(phone);
    return digits >= constants::kMinPhoneDigits && digits <= constants::kMaxPhoneDigits;
}

void ensureValidEmail(const std::string& email) {
    if (!isValidEmail(email)) {
        throw InvalidContactException("Invalid email address: " + email);
    }
}

void ensureValidPhone(const std::string& phone) {
    if (!isValidPhone(phone)) {
        throw InvalidContactException("Invalid phone number: " + phone);
    }
}

} // namespace

ContactInfo::ContactInfo(std::string email, std::string phone)
    : email_(std::move(email)), phone_(std::move(phone)) {
    ensureValidEmail(email_);
    ensureValidPhone(phone_);
}

void ContactInfo::updateEmail(const std::string& email) {
    ensureValidEmail(email);
    email_ = email;
}

void ContactInfo::updatePhone(const std::string& phone) {
    ensureValidPhone(phone);
    phone_ = phone;
}

std::string ContactInfo::maskedEmail() const {
    const std::size_t atPosition = email_.find(constants::kAtSign);
    return std::string(1, email_.front()) + "***" + email_.substr(atPosition);
}

bool ContactInfo::equals(const ContactInfo& other) const noexcept {
    return email_ == other.email_ && phone_ == other.phone_;
}

} // namespace library

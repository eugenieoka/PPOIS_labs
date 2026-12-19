#include "library/core/PersonName.h"

#include "library/exceptions/InvalidPersonNameException.h"

#include <utility>

namespace library {
namespace {

bool isBlank(const std::string& value) noexcept {
    for (const char symbol : value) {
        if (symbol != ' ' && symbol != '\t' && symbol != '\n') {
            return false;
        }
    }
    return true;
}

void ensureValidPart(const std::string& value, const char* partName) {
    if (value.empty() || isBlank(value)) {
        throw InvalidPersonNameException(std::string("Person ") + partName + " must not be empty");
    }
}

} // namespace

PersonName::PersonName(std::string firstName, std::string lastName)
    : firstName_(std::move(firstName)), lastName_(std::move(lastName)) {
    ensureValidPart(firstName_, "first name");
    ensureValidPart(lastName_, "last name");
}

std::string PersonName::fullName() const {
    return firstName_ + " " + lastName_;
}

std::string PersonName::initials() const {
    return std::string(1, firstName_.front()) + ". " + std::string(1, lastName_.front()) + ".";
}

std::string PersonName::shortName() const {
    return lastName_ + " " + std::string(1, firstName_.front()) + ".";
}

bool PersonName::sameAs(const PersonName& other) const noexcept {
    return firstName_ == other.firstName_ && lastName_ == other.lastName_;
}

} // namespace library

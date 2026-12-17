#include "library/core/Address.h"

#include "library/exceptions/InvalidAddressException.h"

#include <utility>

namespace library {
namespace {

void ensureNotEmpty(const std::string& value, const char* fieldName) {
    if (value.empty()) {
        throw InvalidAddressException(std::string("Address ") + fieldName + " must not be empty");
    }
}

} // namespace

Address::Address(std::string street, std::string city, std::string postalCode, std::string building)
    : street_(std::move(street)),
      city_(std::move(city)),
      postalCode_(std::move(postalCode)),
      building_(std::move(building)) {
    ensureNotEmpty(street_, "street");
    ensureNotEmpty(city_, "city");
    ensureNotEmpty(postalCode_, "postal code");
    ensureNotEmpty(building_, "building");
}

std::string Address::format() const {
    return city_ + ", " + street_ + ", " + building_ + ", " + postalCode_;
}

bool Address::sameCity(const Address& other) const noexcept {
    return city_ == other.city_;
}

} // namespace library

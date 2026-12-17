#include "library/catalog/Publisher.h"

#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {

Publisher::Publisher(int64_t publisherId, std::string name, Address address, ContactInfo contact)
    : publisherId_(publisherId),
      name_(std::move(name)),
      address_(std::move(address)),
      contact_(std::move(contact)) {
    if (publisherId_ <= 0) {
        throw InvalidCatalogItemException("Publisher id must be positive");
    }
    if (name_.empty()) {
        throw InvalidCatalogItemException("Publisher name must not be empty");
    }
}

void Publisher::updateContact(const ContactInfo& contact) {
    contact_ = contact;
}

std::string Publisher::label() const {
    return name_ + " (" + address_.city() + ")";
}

} // namespace library

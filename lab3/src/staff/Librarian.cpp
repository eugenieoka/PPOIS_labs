#include "library/staff/Librarian.h"

#include "library/exceptions/InvalidStaffDataException.h"

#include <utility>

namespace library {

Librarian::Librarian(int64_t staffId, PersonName name, ContactInfo contact, LibraryDate hireDate)
    : staffId_(staffId), name_(std::move(name)), contact_(std::move(contact)), hireDate_(hireDate) {
    if (staffId_ <= 0) {
        throw InvalidStaffDataException("Staff id must be positive");
    }
}

std::string Librarian::contactLabel() const {
    return name_.fullName() + " <" + contact_.email() + ">";
}

void Librarian::deactivate() {
    if (!active_) {
        throw InvalidStaffDataException("Librarian is already inactive");
    }
    active_ = false;
}

void Librarian::activate() {
    if (active_) {
        throw InvalidStaffDataException("Librarian is already active");
    }
    active_ = true;
}

} // namespace library

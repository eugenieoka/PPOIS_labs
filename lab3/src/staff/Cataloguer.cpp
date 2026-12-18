#include "library/staff/Cataloguer.h"

#include "library/exceptions/InvalidStaffDataException.h"

#include <utility>

namespace library {

Cataloguer::Cataloguer(int64_t staffId, PersonName name, ContactInfo contact, LibraryDate hireDate)
    : Librarian(staffId, std::move(name), std::move(contact), hireDate) {}

std::string Cataloguer::roleName() const {
    return "Cataloguer";
}

void Cataloguer::addCatalogItem(LibraryCatalog& catalog, std::shared_ptr<CatalogItem> item) {
    if (!isActive()) {
        throw InvalidStaffDataException("Inactive cataloguer cannot modify catalog");
    }
    catalog.addItem(std::move(item));
    ++cataloguedCount_;
}

void Cataloguer::removeCatalogItem(LibraryCatalog& catalog, int64_t itemId) {
    if (!isActive()) {
        throw InvalidStaffDataException("Inactive cataloguer cannot modify catalog");
    }
    catalog.removeItem(itemId);
    ++cataloguedCount_;
}

void Cataloguer::registerCopy(InventoryRegistry& registry, std::shared_ptr<BookCopy> copy) {
    if (!isActive()) {
        throw InvalidStaffDataException("Inactive cataloguer cannot register copies");
    }
    registry.registerCopy(std::move(copy));
    ++cataloguedCount_;
}

} // namespace library

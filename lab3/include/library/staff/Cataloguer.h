#pragma once

#include <cstdint>
#include <memory>

#include "library/catalog/CatalogItem.h"
#include "library/catalog/LibraryCatalog.h"
#include "library/inventory/BookCopy.h"
#include "library/inventory/InventoryRegistry.h"
#include "library/staff/Librarian.h"

namespace library {

class Cataloguer : public Librarian {
public:
    Cataloguer(int64_t staffId, PersonName name, ContactInfo contact, LibraryDate hireDate);

    [[nodiscard]] int cataloguedCount() const noexcept { return cataloguedCount_; }
    [[nodiscard]] std::string roleName() const override;

    void addCatalogItem(LibraryCatalog& catalog, std::shared_ptr<CatalogItem> item);
    void removeCatalogItem(LibraryCatalog& catalog, int64_t itemId);
    void registerCopy(InventoryRegistry& registry, std::shared_ptr<BookCopy> copy);

private:
    int cataloguedCount_ = 0;
};

} // namespace library

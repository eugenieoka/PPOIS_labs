#pragma once

#include <cstdint>
#include <string>

#include "library/core/ContactInfo.h"
#include "library/core/LibraryDate.h"
#include "library/core/PersonName.h"

namespace library {

class Librarian {
public:
    Librarian(int64_t staffId, PersonName name, ContactInfo contact, LibraryDate hireDate);
    virtual ~Librarian() = default;

    [[nodiscard]] int64_t staffId() const noexcept { return staffId_; }
    [[nodiscard]] const PersonName& name() const noexcept { return name_; }
    [[nodiscard]] const ContactInfo& contact() const noexcept { return contact_; }
    [[nodiscard]] const LibraryDate& hireDate() const noexcept { return hireDate_; }
    [[nodiscard]] bool isActive() const noexcept { return active_; }

    [[nodiscard]] virtual std::string roleName() const = 0;
    [[nodiscard]] std::string contactLabel() const;
    void deactivate();
    void activate();

private:
    int64_t staffId_ = 0;
    PersonName name_;
    ContactInfo contact_;
    LibraryDate hireDate_;
    bool active_ = true;
};

} // namespace library

#include "library/staff/StaffDirectory.h"

#include "library/exceptions/InvalidStaffDataException.h"
#include "library/exceptions/StaffNotFoundException.h"

#include <utility>

namespace library {

void StaffDirectory::hire(std::shared_ptr<Librarian> librarian) {
    if (!librarian) {
        throw InvalidStaffDataException("Librarian must not be null");
    }
    for (const auto& existing : librarians_) {
        if (existing->staffId() == librarian->staffId()) {
            throw InvalidStaffDataException("Staff id is already registered");
        }
    }
    librarians_.push_back(std::move(librarian));
}

std::shared_ptr<Librarian> StaffDirectory::findById(int64_t staffId) const {
    for (const auto& librarian : librarians_) {
        if (librarian->staffId() == staffId) {
            return librarian;
        }
    }
    throw StaffNotFoundException("Staff member not found: " + std::to_string(staffId));
}

std::vector<std::shared_ptr<Librarian>> StaffDirectory::findByRole(
    const std::string& roleName) const {
    std::vector<std::shared_ptr<Librarian>> matches;
    for (const auto& librarian : librarians_) {
        if (librarian->roleName() == roleName) {
            matches.push_back(librarian);
        }
    }
    return matches;
}

std::vector<std::shared_ptr<Librarian>> StaffDirectory::activeStaff() const {
    std::vector<std::shared_ptr<Librarian>> active;
    for (const auto& librarian : librarians_) {
        if (librarian->isActive()) {
            active.push_back(librarian);
        }
    }
    return active;
}

void StaffDirectory::deactivate(int64_t staffId) {
    findById(staffId)->deactivate();
}

std::size_t StaffDirectory::totalStaff() const noexcept {
    return librarians_.size();
}

void StaffDirectory::clear() noexcept {
    librarians_.clear();
}

} // namespace library

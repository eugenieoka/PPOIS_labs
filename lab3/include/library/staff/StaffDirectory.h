#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/staff/Librarian.h"

namespace library {

class StaffDirectory {
public:
    void hire(std::shared_ptr<Librarian> librarian);
    [[nodiscard]] std::shared_ptr<Librarian> findById(int64_t staffId) const;
    [[nodiscard]] std::vector<std::shared_ptr<Librarian>> findByRole(
        const std::string& roleName) const;
    [[nodiscard]] std::vector<std::shared_ptr<Librarian>> activeStaff() const;
    void deactivate(int64_t staffId);
    [[nodiscard]] std::size_t totalStaff() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<Librarian>>& librarians() const noexcept {
        return librarians_;
    }
    void clear() noexcept;

private:
    std::vector<std::shared_ptr<Librarian>> librarians_;
};

} // namespace library

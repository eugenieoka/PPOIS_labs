#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/Enums.h"
#include "library/inventory/BookCopy.h"

namespace library {

class InventoryRegistry {
public:
    void registerCopy(std::shared_ptr<BookCopy> copy);
    [[nodiscard]] std::shared_ptr<BookCopy> findCopy(int64_t copyId) const;
    [[nodiscard]] std::shared_ptr<BookCopy> findCopyByInventoryNumber(
        const std::string& inventoryNumber) const;
    [[nodiscard]] std::vector<std::shared_ptr<BookCopy>> availableCopiesFor(int64_t itemId) const;
    [[nodiscard]] std::vector<std::shared_ptr<BookCopy>> copiesByStatus(CopyStatus status) const;
    [[nodiscard]] std::vector<std::shared_ptr<BookCopy>> copiesByCondition(
        CopyCondition condition) const;
    void relocateCopy(int64_t copyId, const std::string& shelfCode);
    void markLost(int64_t copyId);
    [[nodiscard]] std::size_t countByStatus(CopyStatus status) const noexcept;
    [[nodiscard]] std::size_t totalCopies() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<BookCopy>>& copies() const noexcept {
        return copies_;
    }
    void clear() noexcept;

private:
    std::vector<std::shared_ptr<BookCopy>> copies_;
};

} // namespace library

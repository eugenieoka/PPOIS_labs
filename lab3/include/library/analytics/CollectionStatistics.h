#pragma once

#include <cstddef>
#include <string>

namespace library {

class LibraryCatalog;
class InventoryRegistry;

class CollectionStatistics {
public:
    CollectionStatistics(std::size_t catalogItems, std::size_t totalCopies,
                         std::size_t availableCopies, std::size_t onLoanCopies,
                         std::size_t inRepairCopies, std::size_t lostCopies,
                         std::size_t withdrawnCopies);

    [[nodiscard]] static CollectionStatistics snapshot(const LibraryCatalog& catalog,
                                                       const InventoryRegistry& inventory);

    [[nodiscard]] std::size_t catalogItems() const noexcept { return catalogItems_; }
    [[nodiscard]] std::size_t totalCopies() const noexcept { return totalCopies_; }
    [[nodiscard]] std::size_t availableCopies() const noexcept { return availableCopies_; }
    [[nodiscard]] std::size_t onLoanCopies() const noexcept { return onLoanCopies_; }
    [[nodiscard]] std::size_t inRepairCopies() const noexcept { return inRepairCopies_; }
    [[nodiscard]] std::size_t lostCopies() const noexcept { return lostCopies_; }
    [[nodiscard]] std::size_t withdrawnCopies() const noexcept { return withdrawnCopies_; }

    [[nodiscard]] double availableRate() const noexcept;
    [[nodiscard]] std::size_t unavailableCopies() const noexcept;
    [[nodiscard]] bool hasAvailableCopies() const noexcept;
    [[nodiscard]] std::string summary() const;

private:
    std::size_t catalogItems_ = 0;
    std::size_t totalCopies_ = 0;
    std::size_t availableCopies_ = 0;
    std::size_t onLoanCopies_ = 0;
    std::size_t inRepairCopies_ = 0;
    std::size_t lostCopies_ = 0;
    std::size_t withdrawnCopies_ = 0;
};

} // namespace library

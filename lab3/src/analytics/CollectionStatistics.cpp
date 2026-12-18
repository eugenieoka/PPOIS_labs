#include "library/analytics/CollectionStatistics.h"

#include "library/catalog/LibraryCatalog.h"
#include "library/exceptions/InvalidReportException.h"
#include "library/inventory/InventoryRegistry.h"

namespace library {

CollectionStatistics::CollectionStatistics(std::size_t catalogItems, std::size_t totalCopies,
                                           std::size_t availableCopies,
                                           std::size_t onLoanCopies,
                                           std::size_t inRepairCopies, std::size_t lostCopies,
                                           std::size_t withdrawnCopies)
    : catalogItems_(catalogItems),
      totalCopies_(totalCopies),
      availableCopies_(availableCopies),
      onLoanCopies_(onLoanCopies),
      inRepairCopies_(inRepairCopies),
      lostCopies_(lostCopies),
      withdrawnCopies_(withdrawnCopies) {
    const std::size_t countedCopies =
        availableCopies_ + onLoanCopies_ + inRepairCopies_ + lostCopies_ + withdrawnCopies_;
    if (countedCopies > totalCopies_) {
        throw InvalidReportException("Copy status counts exceed total copies");
    }
}

CollectionStatistics CollectionStatistics::snapshot(const LibraryCatalog& catalog,
                                                    const InventoryRegistry& inventory) {
    return CollectionStatistics(catalog.totalItems(), inventory.totalCopies(),
                                inventory.countByStatus(CopyStatus::Available),
                                inventory.countByStatus(CopyStatus::OnLoan),
                                inventory.countByStatus(CopyStatus::InRepair),
                                inventory.countByStatus(CopyStatus::Lost),
                                inventory.countByStatus(CopyStatus::Withdrawn));
}

double CollectionStatistics::availableRate() const noexcept {
    if (totalCopies_ == 0) {
        return 0.0;
    }
    return static_cast<double>(availableCopies_) / static_cast<double>(totalCopies_);
}

std::size_t CollectionStatistics::unavailableCopies() const noexcept {
    return totalCopies_ - availableCopies_;
}

bool CollectionStatistics::hasAvailableCopies() const noexcept {
    return availableCopies_ > 0;
}

std::string CollectionStatistics::summary() const {
    return "Catalog: " + std::to_string(catalogItems_) + " items; copies: " +
           std::to_string(totalCopies_) + " total, " + std::to_string(availableCopies_) +
           " available, " + std::to_string(onLoanCopies_) + " on loan, " +
           std::to_string(inRepairCopies_) + " in repair, " + std::to_string(lostCopies_) +
           " lost, " + std::to_string(withdrawnCopies_) + " withdrawn";
}

} // namespace library

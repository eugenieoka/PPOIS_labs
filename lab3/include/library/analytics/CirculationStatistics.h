#pragma once

#include <cstddef>
#include <string>

#include "library/core/LibraryDate.h"
#include "library/core/Money.h"

namespace library {

class CirculationDesk;
class FineLedger;

class CirculationStatistics {
public:
    CirculationStatistics(std::size_t totalLoans, std::size_t activeLoans,
                          std::size_t returnedLoans, std::size_t overdueLoans,
                          std::size_t totalRenewals, std::size_t finesIssued,
                          Money outstandingFines, Money collectedFines);

    [[nodiscard]] static CirculationStatistics snapshot(const CirculationDesk& desk,
                                                        const FineLedger& ledger,
                                                        const LibraryDate& today);

    [[nodiscard]] std::size_t totalLoans() const noexcept { return totalLoans_; }
    [[nodiscard]] std::size_t activeLoans() const noexcept { return activeLoans_; }
    [[nodiscard]] std::size_t returnedLoans() const noexcept { return returnedLoans_; }
    [[nodiscard]] std::size_t overdueLoans() const noexcept { return overdueLoans_; }
    [[nodiscard]] std::size_t totalRenewals() const noexcept { return totalRenewals_; }
    [[nodiscard]] std::size_t finesIssued() const noexcept { return finesIssued_; }
    [[nodiscard]] const Money& outstandingFines() const noexcept { return outstandingFines_; }
    [[nodiscard]] const Money& collectedFines() const noexcept { return collectedFines_; }

    [[nodiscard]] double overdueRate() const noexcept;
    [[nodiscard]] double averageRenewalsPerLoan() const noexcept;
    [[nodiscard]] double fineCollectionRate() const noexcept;
    [[nodiscard]] bool hasOverdueLoans() const noexcept;
    [[nodiscard]] std::string summary() const;

private:
    std::size_t totalLoans_ = 0;
    std::size_t activeLoans_ = 0;
    std::size_t returnedLoans_ = 0;
    std::size_t overdueLoans_ = 0;
    std::size_t totalRenewals_ = 0;
    std::size_t finesIssued_ = 0;
    Money outstandingFines_;
    Money collectedFines_;
};

} // namespace library

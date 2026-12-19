#include "library/analytics/CirculationStatistics.h"

#include "library/circulation/CirculationDesk.h"
#include "library/circulation/FineLedger.h"
#include "library/exceptions/InvalidReportException.h"

#include <utility>

namespace library {

CirculationStatistics::CirculationStatistics(
    std::size_t totalLoans, std::size_t activeLoans, std::size_t returnedLoans,
    std::size_t overdueLoans, std::size_t totalRenewals, std::size_t finesIssued,
    Money outstandingFines, Money collectedFines)
    : totalLoans_(totalLoans),
      activeLoans_(activeLoans),
      returnedLoans_(returnedLoans),
      overdueLoans_(overdueLoans),
      totalRenewals_(totalRenewals),
      finesIssued_(finesIssued),
      outstandingFines_(std::move(outstandingFines)),
      collectedFines_(std::move(collectedFines)) {
    if (activeLoans_ > totalLoans_ || returnedLoans_ > totalLoans_ ||
        activeLoans_ + returnedLoans_ > totalLoans_) {
        throw InvalidReportException("Loan state counts are inconsistent with total loans");
    }
    if (overdueLoans_ > activeLoans_) {
        throw InvalidReportException("Overdue loans cannot exceed active loans");
    }
    if (outstandingFines_.isNegative() || collectedFines_.isNegative()) {
        throw InvalidReportException("Fine totals must not be negative");
    }
    if (outstandingFines_.currency() != collectedFines_.currency()) {
        throw InvalidReportException("Fine totals must use the same currency");
    }
}

CirculationStatistics CirculationStatistics::snapshot(const CirculationDesk& desk,
                                                      const FineLedger& ledger,
                                                      const LibraryDate& today) {
    std::size_t active = 0;
    std::size_t returned = 0;
    std::size_t renewals = 0;
    for (const auto& loan : desk.loans()) {
        if (loan->isActive()) {
            ++active;
        }
        if (loan->status() == LoanStatus::Returned) {
            ++returned;
        }
        renewals += static_cast<std::size_t>(loan->renewals());
    }

    Money outstanding(0.0, "RUB");
    for (const auto& fine : ledger.outstandingFines()) {
        outstanding = outstanding.add(fine->amount());
    }

    return CirculationStatistics(desk.totalLoans(), active, returned,
                                 desk.overdueLoans(today).size(), renewals,
                                 ledger.fines().size(), outstanding, ledger.totalCollected());
}

double CirculationStatistics::overdueRate() const noexcept {
    if (activeLoans_ == 0) {
        return 0.0;
    }
    return static_cast<double>(overdueLoans_) / static_cast<double>(activeLoans_);
}

double CirculationStatistics::averageRenewalsPerLoan() const noexcept {
    if (totalLoans_ == 0) {
        return 0.0;
    }
    return static_cast<double>(totalRenewals_) / static_cast<double>(totalLoans_);
}

double CirculationStatistics::fineCollectionRate() const noexcept {
    const double collected = collectedFines_.amount();
    const double outstanding = outstandingFines_.amount();
    const double total = collected + outstanding;
    if (total <= 0.0) {
        return 1.0;
    }
    return collected / total;
}

bool CirculationStatistics::hasOverdueLoans() const noexcept {
    return overdueLoans_ > 0;
}

std::string CirculationStatistics::summary() const {
    return "Loans: " + std::to_string(totalLoans_) + " total, " +
           std::to_string(activeLoans_) + " active, " + std::to_string(returnedLoans_) +
           " returned, " + std::to_string(overdueLoans_) + " overdue, " +
           std::to_string(totalRenewals_) + " renewals; fines: " +
           std::to_string(finesIssued_) + " issued, " + collectedFines_.format() +
           " collected, " + outstandingFines_.format() + " outstanding";
}

} // namespace library

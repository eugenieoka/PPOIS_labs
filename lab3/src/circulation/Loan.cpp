#include "library/circulation/Loan.h"

#include "library/Constants.h"
#include "library/circulation/FineSchedule.h"
#include "library/exceptions/InvalidLoanStateException.h"

namespace library {

Loan::Loan(int64_t loanId, int64_t copyId, int64_t memberId, LibraryDate borrowedOn,
           LibraryDate dueOn)
    : loanId_(loanId),
      copyId_(copyId),
      memberId_(memberId),
      borrowedOn_(borrowedOn),
      dueOn_(dueOn) {
    if (loanId_ <= 0 || copyId_ <= 0 || memberId_ <= 0) {
        throw InvalidLoanStateException("Loan ids must be positive");
    }
    if (dueOn_.isBefore(borrowedOn_)) {
        throw InvalidLoanStateException("Loan due date precedes borrow date");
    }
}

int Loan::renewalDays() const noexcept {
    return constants::kDefaultRenewalDays;
}

bool Loan::isActive() const noexcept {
    return status_ == LoanStatus::Active;
}

bool Loan::isOverdueOn(const LibraryDate& today) const noexcept {
    return isActive() && today.isAfter(dueOn_);
}

int Loan::daysOverdueOn(const LibraryDate& today) const noexcept {
    if (!isOverdueOn(today)) {
        return 0;
    }
    return dueOn_.daysUntil(today);
}

bool Loan::canRenew() const noexcept {
    return isActive() && renewals_ < maxRenewals();
}

LibraryDate Loan::renew(const LibraryDate& today) {
    if (!isActive()) {
        throw InvalidLoanStateException("Only an active loan can be renewed");
    }
    if (!canRenew()) {
        throw InvalidLoanStateException("Loan renewal limit is exhausted");
    }
    if (today.isAfter(dueOn_)) {
        throw InvalidLoanStateException("Overdue loan cannot be renewed");
    }
    dueOn_ = dueOn_.addDays(renewalDays());
    ++renewals_;
    return dueOn_;
}

void Loan::markReturned(const LibraryDate& date) {
    if (!isActive()) {
        throw InvalidLoanStateException("Only an active loan can be returned");
    }
    if (date.isBefore(borrowedOn_)) {
        throw InvalidLoanStateException("Return date precedes borrow date");
    }
    returnedOn_ = date;
    status_ = LoanStatus::Returned;
}

Money Loan::calculateFine(const FineSchedule& schedule, const LibraryDate& today) const {
    return schedule.fineFor(daysOverdueOn(today));
}

} // namespace library

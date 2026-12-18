#include "library/circulation/HomeLoan.h"

#include "library/exceptions/InvalidLoanStateException.h"

namespace library {

HomeLoan::HomeLoan(int64_t loanId, int64_t copyId, int64_t memberId, LibraryDate borrowedOn,
                   LibraryDate dueOn, int renewalLimit)
    : Loan(loanId, copyId, memberId, borrowedOn, dueOn), renewalLimit_(renewalLimit) {
    if (renewalLimit_ < 0) {
        throw InvalidLoanStateException("Renewal limit must not be negative");
    }
}

std::string HomeLoan::loanType() const {
    return "HomeLoan";
}

int HomeLoan::maxRenewals() const noexcept {
    return renewalLimit_;
}

} // namespace library

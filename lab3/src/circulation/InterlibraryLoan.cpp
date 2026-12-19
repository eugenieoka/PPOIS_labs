#include "library/circulation/InterlibraryLoan.h"

#include "library/core/TextUtils.h"
#include "library/exceptions/InvalidLoanStateException.h"

#include <utility>

namespace library {

InterlibraryLoan::InterlibraryLoan(int64_t loanId, int64_t copyId, int64_t memberId,
                                   LibraryDate borrowedOn, LibraryDate dueOn,
                                   std::string partnerLibrary, Money requestFee,
                                   LibraryDate arrivalDate)
    : Loan(loanId, copyId, memberId, borrowedOn, dueOn),
      partnerLibrary_(std::move(partnerLibrary)),
      requestFee_(std::move(requestFee)),
      arrivalDate_(arrivalDate) {
    if (partnerLibrary_.empty()) {
        throw InvalidLoanStateException("Partner library must not be empty");
    }
    if (requestFee_.isNegative()) {
        throw InvalidLoanStateException("Interlibrary request fee must not be negative");
    }
}

bool InterlibraryLoan::matchesPartner(const std::string& name) const {
    return text::equalsIgnoreCase(partnerLibrary_, name);
}

std::string InterlibraryLoan::loanType() const {
    return "InterlibraryLoan";
}

int InterlibraryLoan::maxRenewals() const noexcept {
    return 0;
}

} // namespace library

#include "library/circulation/Fine.h"

#include "library/exceptions/FineException.h"

#include <utility>

namespace library {

Fine::Fine(int64_t fineId, int64_t memberId, int64_t loanId, Money amount, LibraryDate issuedOn)
    : fineId_(fineId),
      memberId_(memberId),
      loanId_(loanId),
      amount_(std::move(amount)),
      issuedOn_(issuedOn) {
    if (fineId_ <= 0 || memberId_ <= 0 || loanId_ <= 0) {
        throw FineException("Fine ids must be positive");
    }
    if (amount_.isNegative() || amount_.isZero()) {
        throw FineException("Fine amount must be positive");
    }
}

bool Fine::isOutstanding() const noexcept {
    return status_ == FineStatus::Outstanding;
}

void Fine::pay() {
    if (!isOutstanding()) {
        throw FineException("Only an outstanding fine can be paid");
    }
    status_ = FineStatus::Paid;
}

void Fine::waive() {
    if (!isOutstanding()) {
        throw FineException("Only an outstanding fine can be waived");
    }
    status_ = FineStatus::Waived;
}

std::string Fine::summary() const {
    return "Fine #" + std::to_string(fineId_) + ": " + amount_.format() + " (" +
           toString(status_) + ")";
}

} // namespace library

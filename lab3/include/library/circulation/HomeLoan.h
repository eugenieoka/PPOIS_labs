#pragma once

#include "library/circulation/Loan.h"

namespace library {

class HomeLoan : public Loan {
public:
    HomeLoan(int64_t loanId, int64_t copyId, int64_t memberId, LibraryDate borrowedOn,
             LibraryDate dueOn, int renewalLimit);

    [[nodiscard]] int renewalLimit() const noexcept { return renewalLimit_; }
    [[nodiscard]] std::string loanType() const override;
    [[nodiscard]] int maxRenewals() const noexcept override;

private:
    int renewalLimit_ = 0;
};

} // namespace library

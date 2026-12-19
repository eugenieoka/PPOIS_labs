#pragma once

#include <string>

#include "library/circulation/Loan.h"

namespace library {

class InterlibraryLoan : public Loan {
public:
    InterlibraryLoan(int64_t loanId, int64_t copyId, int64_t memberId, LibraryDate borrowedOn,
                     LibraryDate dueOn, std::string partnerLibrary, Money requestFee,
                     LibraryDate arrivalDate);

    [[nodiscard]] const std::string& partnerLibrary() const noexcept { return partnerLibrary_; }
    [[nodiscard]] const Money& requestFee() const noexcept { return requestFee_; }
    [[nodiscard]] const LibraryDate& arrivalDate() const noexcept { return arrivalDate_; }

    [[nodiscard]] bool matchesPartner(const std::string& name) const;
    [[nodiscard]] std::string loanType() const override;
    [[nodiscard]] int maxRenewals() const noexcept override;

private:
    std::string partnerLibrary_;
    Money requestFee_;
    LibraryDate arrivalDate_;
};

} // namespace library

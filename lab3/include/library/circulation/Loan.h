#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "library/Enums.h"
#include "library/core/LibraryDate.h"
#include "library/core/Money.h"

namespace library {

class FineSchedule;

class Loan {
public:
    Loan(int64_t loanId, int64_t copyId, int64_t memberId, LibraryDate borrowedOn,
         LibraryDate dueOn);
    virtual ~Loan() = default;

    [[nodiscard]] int64_t loanId() const noexcept { return loanId_; }
    [[nodiscard]] int64_t copyId() const noexcept { return copyId_; }
    [[nodiscard]] int64_t memberId() const noexcept { return memberId_; }
    [[nodiscard]] const LibraryDate& borrowedOn() const noexcept { return borrowedOn_; }
    [[nodiscard]] const LibraryDate& dueOn() const noexcept { return dueOn_; }
    [[nodiscard]] const std::optional<LibraryDate>& returnedOn() const noexcept {
        return returnedOn_;
    }
    [[nodiscard]] int renewals() const noexcept { return renewals_; }
    [[nodiscard]] LoanStatus status() const noexcept { return status_; }

    [[nodiscard]] virtual std::string loanType() const = 0;
    [[nodiscard]] virtual int maxRenewals() const noexcept = 0;
    [[nodiscard]] virtual int renewalDays() const noexcept;

    [[nodiscard]] bool isActive() const noexcept;
    [[nodiscard]] bool isOverdueOn(const LibraryDate& today) const noexcept;
    [[nodiscard]] int daysOverdueOn(const LibraryDate& today) const noexcept;
    [[nodiscard]] bool canRenew() const noexcept;
    [[nodiscard]] LibraryDate renew(const LibraryDate& today);
    void markReturned(const LibraryDate& date);
    [[nodiscard]] Money calculateFine(const FineSchedule& schedule,
                                      const LibraryDate& today) const;

private:
    int64_t loanId_ = 0;
    int64_t copyId_ = 0;
    int64_t memberId_ = 0;
    LibraryDate borrowedOn_;
    LibraryDate dueOn_;
    std::optional<LibraryDate> returnedOn_;
    int renewals_ = 0;
    LoanStatus status_ = LoanStatus::Active;
};

} // namespace library

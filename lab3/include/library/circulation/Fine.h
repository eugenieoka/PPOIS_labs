#pragma once

#include <cstdint>
#include <string>

#include "library/Enums.h"
#include "library/core/LibraryDate.h"
#include "library/core/Money.h"

namespace library {

class Fine {
public:
    Fine(int64_t fineId, int64_t memberId, int64_t loanId, Money amount, LibraryDate issuedOn);

    [[nodiscard]] int64_t fineId() const noexcept { return fineId_; }
    [[nodiscard]] int64_t memberId() const noexcept { return memberId_; }
    [[nodiscard]] int64_t loanId() const noexcept { return loanId_; }
    [[nodiscard]] const Money& amount() const noexcept { return amount_; }
    [[nodiscard]] const LibraryDate& issuedOn() const noexcept { return issuedOn_; }
    [[nodiscard]] FineStatus status() const noexcept { return status_; }

    [[nodiscard]] bool isOutstanding() const noexcept;
    void pay();
    void waive();
    [[nodiscard]] std::string summary() const;

private:
    int64_t fineId_ = 0;
    int64_t memberId_ = 0;
    int64_t loanId_ = 0;
    Money amount_;
    LibraryDate issuedOn_;
    FineStatus status_ = FineStatus::Outstanding;
};

} // namespace library

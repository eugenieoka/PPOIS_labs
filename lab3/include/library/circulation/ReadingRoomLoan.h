#pragma once

#include <string>

#include "library/circulation/Loan.h"

namespace library {

class ReadingRoomLoan : public Loan {
public:
    ReadingRoomLoan(int64_t loanId, int64_t copyId, int64_t memberId, LibraryDate borrowedOn,
                    LibraryDate dueOn, std::string roomNumber);

    [[nodiscard]] const std::string& roomNumber() const noexcept { return roomNumber_; }
    [[nodiscard]] bool isInHouse() const noexcept;
    [[nodiscard]] std::string loanType() const override;
    [[nodiscard]] int maxRenewals() const noexcept override;
    [[nodiscard]] int renewalDays() const noexcept override;

private:
    std::string roomNumber_;
};

} // namespace library

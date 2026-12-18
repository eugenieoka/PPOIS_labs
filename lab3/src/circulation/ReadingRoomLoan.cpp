#include "library/circulation/ReadingRoomLoan.h"

#include "library/exceptions/InvalidLoanStateException.h"

#include <utility>

namespace library {

ReadingRoomLoan::ReadingRoomLoan(int64_t loanId, int64_t copyId, int64_t memberId,
                                 LibraryDate borrowedOn, LibraryDate dueOn,
                                 std::string roomNumber)
    : Loan(loanId, copyId, memberId, borrowedOn, dueOn), roomNumber_(std::move(roomNumber)) {
    if (roomNumber_.empty()) {
        throw InvalidLoanStateException("Reading room number must not be empty");
    }
}

bool ReadingRoomLoan::isInHouse() const noexcept {
    return true;
}

std::string ReadingRoomLoan::loanType() const {
    return "ReadingRoomLoan";
}

int ReadingRoomLoan::maxRenewals() const noexcept {
    return 0;
}

int ReadingRoomLoan::renewalDays() const noexcept {
    return 0;
}

} // namespace library

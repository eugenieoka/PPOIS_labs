#include "library/circulation/CirculationDesk.h"

#include "library/Constants.h"
#include "library/circulation/HomeLoan.h"
#include "library/circulation/ReadingRoomLoan.h"
#include "library/exceptions/InvalidLoanStateException.h"
#include "library/exceptions/InvalidMemberDataException.h"
#include "library/exceptions/ItemNotAvailableException.h"
#include "library/exceptions/LoanLimitExceededException.h"
#include "library/exceptions/LoanNotFoundException.h"
#include "library/exceptions/MemberSuspendedException.h"

#include <utility>

namespace library {

CirculationDesk::CirculationDesk(InventoryRegistry& inventory) : inventory_(&inventory) {}

void CirculationDesk::ensureMemberCanBorrow(const Member& member, const LibraryDate& today) const {
    if (member.status() == MemberStatus::Suspended) {
        throw MemberSuspendedException("Member is suspended and cannot borrow");
    }
    if (!member.canBorrowOn(today)) {
        throw InvalidMemberDataException("Membership is not valid on the borrow date");
    }
    const auto active = activeLoansForMember(member.memberId());
    if (active.size() >= static_cast<std::size_t>(member.borrowLimit())) {
        throw LoanLimitExceededException("Member has reached the loan limit");
    }
}

void CirculationDesk::ensureCopyAvailable(const BookCopy& copy) {
    if (!copy.isAvailable()) {
        throw ItemNotAvailableException("Copy is not available for loan");
    }
}

std::shared_ptr<Loan> CirculationDesk::checkout(std::shared_ptr<BookCopy> copy,
                                                std::shared_ptr<Member> member,
                                                LibraryDate today) {
    if (!copy || !member) {
        throw InvalidLoanStateException("Checkout requires copy and member");
    }
    ensureMemberCanBorrow(*member, today);
    ensureCopyAvailable(*copy);
    auto loan = std::make_shared<HomeLoan>(nextLoanId_, copy->copyId(), member->memberId(), today,
                                           today.addDays(member->loanDays()),
                                           constants::kDefaultRenewalLimit);
    copy->borrow();
    ++nextLoanId_;
    loans_.push_back(loan);
    return loan;
}

std::shared_ptr<Loan> CirculationDesk::startReadingRoomLoan(std::shared_ptr<BookCopy> copy,
                                                           std::shared_ptr<Member> member,
                                                           LibraryDate today,
                                                           std::string roomNumber) {
    if (!copy || !member) {
        throw InvalidLoanStateException("Reading room loan requires copy and member");
    }
    ensureMemberCanBorrow(*member, today);
    ensureCopyAvailable(*copy);
    auto loan = std::make_shared<ReadingRoomLoan>(
        nextLoanId_, copy->copyId(), member->memberId(), today,
        today.addDays(constants::kReadingRoomMaxDays), std::move(roomNumber));
    copy->borrow();
    ++nextLoanId_;
    loans_.push_back(loan);
    return loan;
}

LibraryDate CirculationDesk::renewLoan(int64_t loanId, LibraryDate today) {
    return findLoan(loanId)->renew(today);
}

void CirculationDesk::acceptReturn(int64_t loanId, LibraryDate today) {
    const auto loan = findLoan(loanId);
    loan->markReturned(today);
    inventory_->findCopy(loan->copyId())->returnCopy();
}

std::shared_ptr<Loan> CirculationDesk::findLoan(int64_t loanId) const {
    for (const auto& loan : loans_) {
        if (loan->loanId() == loanId) {
            return loan;
        }
    }
    throw LoanNotFoundException("Loan not found: " + std::to_string(loanId));
}

std::vector<std::shared_ptr<Loan>> CirculationDesk::activeLoans() const {
    std::vector<std::shared_ptr<Loan>> active;
    for (const auto& loan : loans_) {
        if (loan->isActive()) {
            active.push_back(loan);
        }
    }
    return active;
}

std::vector<std::shared_ptr<Loan>> CirculationDesk::activeLoansForMember(int64_t memberId) const {
    std::vector<std::shared_ptr<Loan>> active;
    for (const auto& loan : loans_) {
        if (loan->isActive() && loan->memberId() == memberId) {
            active.push_back(loan);
        }
    }
    return active;
}

std::vector<std::shared_ptr<Loan>> CirculationDesk::overdueLoans(
    const LibraryDate& today) const {
    std::vector<std::shared_ptr<Loan>> overdue;
    for (const auto& loan : loans_) {
        if (loan->isOverdueOn(today)) {
            overdue.push_back(loan);
        }
    }
    return overdue;
}

std::vector<std::shared_ptr<Loan>> CirculationDesk::loansForCopy(int64_t copyId) const {
    std::vector<std::shared_ptr<Loan>> matches;
    for (const auto& loan : loans_) {
        if (loan->copyId() == copyId) {
            matches.push_back(loan);
        }
    }
    return matches;
}

std::size_t CirculationDesk::totalLoans() const noexcept {
    return loans_.size();
}

} // namespace library

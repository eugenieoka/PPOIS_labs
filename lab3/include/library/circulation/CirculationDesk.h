#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "library/circulation/Loan.h"
#include "library/inventory/InventoryRegistry.h"
#include "library/members/Member.h"

namespace library {

class CirculationDesk {
public:
    explicit CirculationDesk(InventoryRegistry& inventory);

    [[nodiscard]] std::shared_ptr<Loan> checkout(std::shared_ptr<BookCopy> copy,
                                                 std::shared_ptr<Member> member,
                                                 LibraryDate today);
    [[nodiscard]] std::shared_ptr<Loan> startReadingRoomLoan(std::shared_ptr<BookCopy> copy,
                                                             std::shared_ptr<Member> member,
                                                             LibraryDate today,
                                                             std::string roomNumber);
    [[nodiscard]] LibraryDate renewLoan(int64_t loanId, LibraryDate today);
    void acceptReturn(int64_t loanId, LibraryDate today);
    [[nodiscard]] std::shared_ptr<Loan> findLoan(int64_t loanId) const;
    [[nodiscard]] std::vector<std::shared_ptr<Loan>> activeLoans() const;
    [[nodiscard]] std::vector<std::shared_ptr<Loan>> activeLoansForMember(int64_t memberId) const;
    [[nodiscard]] std::vector<std::shared_ptr<Loan>> overdueLoans(const LibraryDate& today) const;
    [[nodiscard]] std::vector<std::shared_ptr<Loan>> loansForCopy(int64_t copyId) const;
    [[nodiscard]] std::size_t totalLoans() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<Loan>>& loans() const noexcept { return loans_; }

private:
    void ensureMemberCanBorrow(const Member& member, const LibraryDate& today) const;
    static void ensureCopyAvailable(const BookCopy& copy);

    std::vector<std::shared_ptr<Loan>> loans_;
    InventoryRegistry* inventory_ = nullptr;
    int64_t nextLoanId_ = 1;
};

} // namespace library

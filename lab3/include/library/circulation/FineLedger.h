#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "library/Enums.h"
#include "library/circulation/FeePayment.h"
#include "library/circulation/Fine.h"

namespace library {

class FineLedger {
public:
    [[nodiscard]] std::shared_ptr<Fine> issueFine(int64_t memberId, int64_t loanId, Money amount,
                                                  LibraryDate issuedOn);
    [[nodiscard]] std::shared_ptr<Fine> findFine(int64_t fineId) const;
    [[nodiscard]] std::shared_ptr<FeePayment> payFine(int64_t fineId, const Money& amount,
                                                      PaymentMethod method,
                                                      LibraryDate paidOn);
    void waiveFine(int64_t fineId);
    [[nodiscard]] Money outstandingForMember(int64_t memberId) const;
    [[nodiscard]] Money totalCollected() const;
    [[nodiscard]] std::vector<std::shared_ptr<Fine>> outstandingFines() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Fine>>& fines() const noexcept {
        return fines_;
    }
    [[nodiscard]] const std::vector<std::shared_ptr<FeePayment>>& payments() const noexcept {
        return payments_;
    }

private:
    std::vector<std::shared_ptr<Fine>> fines_;
    std::vector<std::shared_ptr<FeePayment>> payments_;
    int64_t nextFineId_ = 1;
    int64_t nextPaymentId_ = 1;
};

} // namespace library

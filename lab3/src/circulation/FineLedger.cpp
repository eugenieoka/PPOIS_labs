#include "library/circulation/FineLedger.h"

#include "library/exceptions/FineException.h"

#include <optional>
#include <utility>

namespace library {
namespace {

Money sumMoney(const std::vector<Money>& amounts) {
    std::optional<Money> total;
    for (const auto& amount : amounts) {
        total = total ? total->add(amount) : amount;
    }
    return total.value_or(Money(0.0, "RUB"));
}

} // namespace

std::shared_ptr<Fine> FineLedger::issueFine(int64_t memberId, int64_t loanId, Money amount,
                                            LibraryDate issuedOn) {
    const int64_t fineId = nextFineId_;
    auto fine = std::make_shared<Fine>(fineId, memberId, loanId, std::move(amount), issuedOn);
    ++nextFineId_;
    fines_.push_back(fine);
    return fine;
}

std::shared_ptr<Fine> FineLedger::findFine(int64_t fineId) const {
    for (const auto& fine : fines_) {
        if (fine->fineId() == fineId) {
            return fine;
        }
    }
    throw FineException("Fine not found: " + std::to_string(fineId));
}

std::shared_ptr<FeePayment> FineLedger::payFine(int64_t fineId, const Money& amount,
                                                PaymentMethod method, LibraryDate paidOn) {
    const auto fine = findFine(fineId);
    if (!fine->isOutstanding()) {
        throw FineException("Fine is not outstanding");
    }
    const int64_t paymentId = nextPaymentId_;
    auto payment = std::make_shared<FeePayment>(paymentId, fineId, amount, method, paidOn);
    payment->process(fine->amount());
    fine->pay();
    ++nextPaymentId_;
    payments_.push_back(payment);
    return payment;
}

void FineLedger::waiveFine(int64_t fineId) {
    findFine(fineId)->waive();
}

Money FineLedger::outstandingForMember(int64_t memberId) const {
    std::vector<Money> amounts;
    for (const auto& fine : fines_) {
        if (fine->memberId() == memberId && fine->isOutstanding()) {
            amounts.push_back(fine->amount());
        }
    }
    return sumMoney(amounts);
}

Money FineLedger::totalCollected() const {
    std::vector<Money> amounts;
    for (const auto& payment : payments_) {
        if (payment->isSuccessful()) {
            amounts.push_back(payment->amount());
        }
    }
    return sumMoney(amounts);
}

std::vector<std::shared_ptr<Fine>> FineLedger::outstandingFines() const {
    std::vector<std::shared_ptr<Fine>> outstanding;
    for (const auto& fine : fines_) {
        if (fine->isOutstanding()) {
            outstanding.push_back(fine);
        }
    }
    return outstanding;
}

} // namespace library

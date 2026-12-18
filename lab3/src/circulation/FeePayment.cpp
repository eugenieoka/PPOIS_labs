#include "library/circulation/FeePayment.h"

#include "library/exceptions/FineException.h"
#include "library/exceptions/InsufficientPaymentException.h"

#include <utility>

namespace library {

FeePayment::FeePayment(int64_t paymentId, int64_t fineId, Money amount, PaymentMethod method,
                       LibraryDate paidOn)
    : paymentId_(paymentId),
      fineId_(fineId),
      amount_(std::move(amount)),
      method_(method),
      paidOn_(paidOn) {
    if (paymentId_ <= 0 || fineId_ <= 0) {
        throw FineException("Payment ids must be positive");
    }
    if (amount_.isNegative() || amount_.isZero()) {
        throw FineException("Payment amount must be positive");
    }
}

void FeePayment::process(const Money& dueAmount) {
    if (status_ != PaymentStatus::Pending) {
        throw FineException("Payment has already been processed");
    }
    if (amount_.currency() != dueAmount.currency() || amount_.amount() < dueAmount.amount()) {
        throw InsufficientPaymentException("Payment amount is less than the outstanding fine");
    }
    status_ = PaymentStatus::Completed;
}

void FeePayment::refund() {
    if (status_ != PaymentStatus::Completed) {
        throw FineException("Only a completed payment can be refunded");
    }
    status_ = PaymentStatus::Refunded;
}

bool FeePayment::isSuccessful() const noexcept {
    return status_ == PaymentStatus::Completed;
}

std::string FeePayment::summary() const {
    return "Payment #" + std::to_string(paymentId_) + ": " + amount_.format() + " via " +
           toString(method_) + " (" + toString(status_) + ")";
}

} // namespace library

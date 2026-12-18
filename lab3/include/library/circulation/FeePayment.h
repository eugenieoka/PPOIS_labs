#pragma once

#include <cstdint>
#include <string>

#include "library/Enums.h"
#include "library/core/LibraryDate.h"
#include "library/core/Money.h"

namespace library {

class FeePayment {
public:
    FeePayment(int64_t paymentId, int64_t fineId, Money amount, PaymentMethod method,
               LibraryDate paidOn);

    [[nodiscard]] int64_t paymentId() const noexcept { return paymentId_; }
    [[nodiscard]] int64_t fineId() const noexcept { return fineId_; }
    [[nodiscard]] const Money& amount() const noexcept { return amount_; }
    [[nodiscard]] PaymentMethod method() const noexcept { return method_; }
    [[nodiscard]] const LibraryDate& paidOn() const noexcept { return paidOn_; }
    [[nodiscard]] PaymentStatus status() const noexcept { return status_; }

    void process(const Money& dueAmount);
    void refund();
    [[nodiscard]] bool isSuccessful() const noexcept;
    [[nodiscard]] std::string summary() const;

private:
    int64_t paymentId_ = 0;
    int64_t fineId_ = 0;
    Money amount_;
    PaymentMethod method_ = PaymentMethod::Cash;
    LibraryDate paidOn_;
    PaymentStatus status_ = PaymentStatus::Pending;
};

} // namespace library

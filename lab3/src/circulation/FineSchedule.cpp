#include "library/circulation/FineSchedule.h"

#include "library/exceptions/FineException.h"

#include <utility>

namespace library {

FineSchedule::FineSchedule(Money dailyRate, Money maxFine, int graceDays,
                           double lostItemMultiplier)
    : dailyRate_(std::move(dailyRate)),
      maxFine_(std::move(maxFine)),
      graceDays_(graceDays),
      lostItemMultiplier_(lostItemMultiplier) {
    if (dailyRate_.isNegative() || maxFine_.isNegative()) {
        throw FineException("Fine rates must not be negative");
    }
    if (dailyRate_.currency() != maxFine_.currency()) {
        throw FineException("Fine rates must use the same currency");
    }
    if (graceDays_ < 0 || lostItemMultiplier_ < 0.0) {
        throw FineException("Grace days and lost item multiplier must not be negative");
    }
}

bool FineSchedule::hasGracePeriod(int daysOverdue) const noexcept {
    return daysOverdue <= graceDays_;
}

Money FineSchedule::fineFor(int daysOverdue) const {
    if (daysOverdue < 0) {
        throw FineException("Days overdue must not be negative");
    }
    if (hasGracePeriod(daysOverdue)) {
        return Money(0.0, dailyRate_.currency());
    }
    const int chargeableDays = daysOverdue - graceDays_;
    const Money amount = dailyRate_.multiply(static_cast<double>(chargeableDays));
    if (amount.amount() > maxFine_.amount()) {
        return maxFine_;
    }
    return amount;
}

Money FineSchedule::lostItemCharge(const Money& replacementPrice) const {
    if (replacementPrice.isNegative()) {
        throw FineException("Replacement price must not be negative");
    }
    return replacementPrice.multiply(lostItemMultiplier_);
}

} // namespace library

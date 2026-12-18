#pragma once

#include "library/core/Money.h"

namespace library {

class FineSchedule {
public:
    FineSchedule(Money dailyRate, Money maxFine, int graceDays, double lostItemMultiplier);

    [[nodiscard]] const Money& dailyRate() const noexcept { return dailyRate_; }
    [[nodiscard]] const Money& maxFine() const noexcept { return maxFine_; }
    [[nodiscard]] int graceDays() const noexcept { return graceDays_; }
    [[nodiscard]] double lostItemMultiplier() const noexcept { return lostItemMultiplier_; }

    [[nodiscard]] bool hasGracePeriod(int daysOverdue) const noexcept;
    [[nodiscard]] Money fineFor(int daysOverdue) const;
    [[nodiscard]] Money lostItemCharge(const Money& replacementPrice) const;

private:
    Money dailyRate_;
    Money maxFine_;
    int graceDays_ = 0;
    double lostItemMultiplier_ = 0.0;
};

} // namespace library

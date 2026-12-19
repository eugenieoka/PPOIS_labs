#pragma once

#include <cstdint>
#include <string>

#include "library/core/LibraryDate.h"
#include "library/core/Money.h"

namespace library {

class RestorationJob {
public:
    RestorationJob(int64_t jobId, int64_t copyId, std::string restorerName,
                   LibraryDate startedOn, Money cost);

    [[nodiscard]] int64_t jobId() const noexcept { return jobId_; }
    [[nodiscard]] int64_t copyId() const noexcept { return copyId_; }
    [[nodiscard]] const std::string& restorerName() const noexcept { return restorerName_; }
    [[nodiscard]] const LibraryDate& startedOn() const noexcept { return startedOn_; }
    [[nodiscard]] const LibraryDate& completedOn() const noexcept { return completedOn_; }
    [[nodiscard]] const Money& cost() const noexcept { return cost_; }
    [[nodiscard]] bool completed() const noexcept { return completed_; }

    void complete(LibraryDate date);
    [[nodiscard]] int durationDays() const;
    [[nodiscard]] bool isOverdue(const LibraryDate& today, int allowedDays) const;
    [[nodiscard]] std::string summary() const;

private:
    int64_t jobId_ = 0;
    int64_t copyId_ = 0;
    std::string restorerName_;
    LibraryDate startedOn_;
    LibraryDate completedOn_;
    Money cost_;
    bool completed_ = false;
};

} // namespace library

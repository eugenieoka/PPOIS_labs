#pragma once

#include <cstdint>
#include <string>

#include "library/core/LibraryDate.h"
#include "library/core/Money.h"

namespace library {

class DamageReport {
public:
    DamageReport(int64_t reportId, int64_t copyId, std::string description,
                 LibraryDate reportedOn, Money repairCost);

    [[nodiscard]] int64_t reportId() const noexcept { return reportId_; }
    [[nodiscard]] int64_t copyId() const noexcept { return copyId_; }
    [[nodiscard]] const std::string& description() const noexcept { return description_; }
    [[nodiscard]] const LibraryDate& reportedOn() const noexcept { return reportedOn_; }
    [[nodiscard]] const Money& repairCost() const noexcept { return repairCost_; }
    [[nodiscard]] bool resolved() const noexcept { return resolved_; }
    [[nodiscard]] bool isOpen() const noexcept;
    void resolve();
    [[nodiscard]] std::string summary() const;

private:
    int64_t reportId_ = 0;
    int64_t copyId_ = 0;
    std::string description_;
    LibraryDate reportedOn_;
    Money repairCost_;
    bool resolved_ = false;
};

} // namespace library

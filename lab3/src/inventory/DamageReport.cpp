#include "library/inventory/DamageReport.h"

#include "library/exceptions/InvalidCopyStateException.h"
#include "library/exceptions/InvalidInventoryDataException.h"

#include <utility>

namespace library {

DamageReport::DamageReport(int64_t reportId, int64_t copyId, std::string description,
                           LibraryDate reportedOn, Money repairCost)
    : reportId_(reportId),
      copyId_(copyId),
      description_(std::move(description)),
      reportedOn_(reportedOn),
      repairCost_(std::move(repairCost)) {
    if (reportId_ <= 0 || copyId_ <= 0) {
        throw InvalidInventoryDataException("Damage report ids must be positive");
    }
    if (description_.empty()) {
        throw InvalidInventoryDataException("Damage report description must not be empty");
    }
    if (repairCost_.isNegative()) {
        throw InvalidInventoryDataException("Repair cost must not be negative");
    }
}

bool DamageReport::isOpen() const noexcept {
    return !resolved_;
}

void DamageReport::resolve() {
    if (resolved_) {
        throw InvalidCopyStateException("Damage report is already resolved");
    }
    resolved_ = true;
}

std::string DamageReport::summary() const {
    const std::string state = resolved_ ? "resolved" : "open";
    return "Report #" + std::to_string(reportId_) + ": " + description_ + " (" +
           repairCost_.format() + ", " + state + ")";
}

} // namespace library

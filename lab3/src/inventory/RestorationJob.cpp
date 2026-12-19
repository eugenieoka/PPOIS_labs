#include "library/inventory/RestorationJob.h"

#include "library/exceptions/InvalidCopyStateException.h"
#include "library/exceptions/InvalidInventoryDataException.h"

#include <utility>

namespace library {

RestorationJob::RestorationJob(int64_t jobId, int64_t copyId, std::string restorerName,
                               LibraryDate startedOn, Money cost)
    : jobId_(jobId),
      copyId_(copyId),
      restorerName_(std::move(restorerName)),
      startedOn_(startedOn),
      cost_(std::move(cost)) {
    if (jobId_ <= 0 || copyId_ <= 0) {
        throw InvalidInventoryDataException("Restoration job ids must be positive");
    }
    if (restorerName_.empty()) {
        throw InvalidInventoryDataException("Restorer name must not be empty");
    }
    if (cost_.isNegative()) {
        throw InvalidInventoryDataException("Restoration cost must not be negative");
    }
}

void RestorationJob::complete(LibraryDate date) {
    if (completed_) {
        throw InvalidCopyStateException("Restoration job is already completed");
    }
    if (date.isBefore(startedOn_)) {
        throw InvalidCopyStateException("Completion date precedes start date");
    }
    completedOn_ = date;
    completed_ = true;
}

int RestorationJob::durationDays() const {
    if (!completed_) {
        throw InvalidCopyStateException("Restoration job is not completed yet");
    }
    return startedOn_.daysUntil(completedOn_);
}

bool RestorationJob::isOverdue(const LibraryDate& today, int allowedDays) const {
    if (allowedDays < 0) {
        throw InvalidInventoryDataException("Allowed restoration days must not be negative");
    }
    if (completed_) {
        return false;
    }
    const LibraryDate deadline = startedOn_.addDays(allowedDays);
    return today.isAfter(deadline);
}

std::string RestorationJob::summary() const {
    const std::string state = completed_ ? "completed" : "in progress";
    return "Restoration #" + std::to_string(jobId_) + " for copy " + std::to_string(copyId_) +
           ": " + state + ", " + cost_.format();
}

} // namespace library

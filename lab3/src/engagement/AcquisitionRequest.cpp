#include "library/engagement/AcquisitionRequest.h"

#include "library/Constants.h"
#include "library/exceptions/AcquisitionException.h"

#include <utility>

namespace library {

AcquisitionRequest::AcquisitionRequest(int64_t requestId, std::string title,
                                       std::string authorName, std::string publisherName,
                                       int quantity, Money estimatedCost, int64_t requestedBy,
                                       LibraryDate requestedOn)
    : requestId_(requestId),
      title_(std::move(title)),
      authorName_(std::move(authorName)),
      publisherName_(std::move(publisherName)),
      quantity_(quantity),
      estimatedCost_(std::move(estimatedCost)),
      requestedBy_(requestedBy),
      requestedOn_(requestedOn) {
    if (requestId_ <= 0 || requestedBy_ <= 0) {
        throw AcquisitionException("Acquisition request ids must be positive");
    }
    if (title_.empty() || authorName_.empty() || publisherName_.empty()) {
        throw AcquisitionException("Acquisition request requires title, author and publisher");
    }
    if (quantity_ < constants::kMinAcquisitionQuantity ||
        quantity_ > constants::kMaxAcquisitionQuantity) {
        throw AcquisitionException("Acquisition quantity is out of range");
    }
    if (estimatedCost_.isNegative() || estimatedCost_.isZero()) {
        throw AcquisitionException("Estimated acquisition cost must be positive");
    }
}

bool AcquisitionRequest::isOpen() const noexcept {
    return status_ != AcquisitionStatus::Received && status_ != AcquisitionStatus::Rejected;
}

void AcquisitionRequest::approve(LibraryDate approvedOn) {
    if (status_ != AcquisitionStatus::Requested) {
        throw AcquisitionException("Only requested acquisitions can be approved");
    }
    if (approvedOn.isBefore(requestedOn_)) {
        throw AcquisitionException("Approval date precedes request date");
    }
    status_ = AcquisitionStatus::Approved;
    approvedOn_ = approvedOn;
}

void AcquisitionRequest::markOrdered() {
    if (status_ != AcquisitionStatus::Approved) {
        throw AcquisitionException("Only approved acquisitions can be ordered");
    }
    status_ = AcquisitionStatus::Ordered;
}

void AcquisitionRequest::receive(LibraryDate receivedOn) {
    if (status_ != AcquisitionStatus::Ordered) {
        throw AcquisitionException("Only ordered acquisitions can be received");
    }
    if (approvedOn_.has_value() && receivedOn.isBefore(*approvedOn_)) {
        throw AcquisitionException("Receipt date precedes approval date");
    }
    status_ = AcquisitionStatus::Received;
    receivedOn_ = receivedOn;
}

void AcquisitionRequest::reject() {
    if (status_ != AcquisitionStatus::Requested) {
        throw AcquisitionException("Only requested acquisitions can be rejected");
    }
    status_ = AcquisitionStatus::Rejected;
}

Money AcquisitionRequest::totalCost() const {
    return estimatedCost_.multiply(static_cast<double>(quantity_));
}

std::string AcquisitionRequest::summary() const {
    return "Request #" + std::to_string(requestId_) + ": " + title_ + " x" +
           std::to_string(quantity_) + " (" + toString(status_) + ") - " + totalCost().format();
}

} // namespace library

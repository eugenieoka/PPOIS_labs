#include "library/engagement/AcquisitionsDesk.h"

#include "library/exceptions/AcquisitionException.h"

#include <utility>

namespace library {

std::shared_ptr<AcquisitionRequest> AcquisitionsDesk::submitRequest(
    std::string title, std::string authorName, std::string publisherName, int quantity,
    Money estimatedCost, int64_t requestedBy, LibraryDate requestedOn) {
    auto request = std::make_shared<AcquisitionRequest>(
        nextRequestId_, std::move(title), std::move(authorName), std::move(publisherName), quantity,
        std::move(estimatedCost), requestedBy, requestedOn);
    ++nextRequestId_;
    requests_.push_back(request);
    return request;
}

std::shared_ptr<AcquisitionRequest> AcquisitionsDesk::findById(int64_t requestId) const {
    for (const auto& request : requests_) {
        if (request->requestId() == requestId) {
            return request;
        }
    }
    throw AcquisitionException("Acquisition request not found: #" + std::to_string(requestId));
}

std::shared_ptr<AcquisitionRequest> AcquisitionsDesk::approve(int64_t requestId) {
    auto request = findById(requestId);
    request->approve(request->requestedOn());
    return request;
}

std::shared_ptr<AcquisitionRequest> AcquisitionsDesk::approve(int64_t requestId,
                                                              LibraryDate approvedOn) {
    auto request = findById(requestId);
    request->approve(approvedOn);
    return request;
}

std::shared_ptr<AcquisitionRequest> AcquisitionsDesk::reject(int64_t requestId) {
    auto request = findById(requestId);
    request->reject();
    return request;
}

std::shared_ptr<AcquisitionRequest> AcquisitionsDesk::markOrdered(int64_t requestId) {
    auto request = findById(requestId);
    request->markOrdered();
    return request;
}

std::shared_ptr<AcquisitionRequest> AcquisitionsDesk::receive(int64_t requestId,
                                                              LibraryDate receivedOn) {
    auto request = findById(requestId);
    request->receive(receivedOn);
    return request;
}

std::vector<std::shared_ptr<AcquisitionRequest>> AcquisitionsDesk::requestsByStatus(
    AcquisitionStatus status) const {
    std::vector<std::shared_ptr<AcquisitionRequest>> matches;
    for (const auto& request : requests_) {
        if (request->status() == status) {
            matches.push_back(request);
        }
    }
    return matches;
}

std::vector<std::shared_ptr<AcquisitionRequest>> AcquisitionsDesk::openRequests() const {
    std::vector<std::shared_ptr<AcquisitionRequest>> open;
    for (const auto& request : requests_) {
        if (request->isOpen()) {
            open.push_back(request);
        }
    }
    return open;
}

Money AcquisitionsDesk::totalEstimatedCost() const {
    Money total(0.0, "RUB");
    for (const auto& request : requests_) {
        if (request->status() != AcquisitionStatus::Rejected) {
            total = total.add(request->totalCost());
        }
    }
    return total;
}

std::size_t AcquisitionsDesk::totalRequests() const noexcept {
    return requests_.size();
}

} // namespace library

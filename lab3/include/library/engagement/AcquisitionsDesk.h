#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/engagement/AcquisitionRequest.h"

namespace library {

class AcquisitionsDesk {
public:
    [[nodiscard]] std::shared_ptr<AcquisitionRequest> submitRequest(
        std::string title, std::string authorName, std::string publisherName, int quantity,
        Money estimatedCost, int64_t requestedBy, LibraryDate requestedOn);
    [[nodiscard]] std::shared_ptr<AcquisitionRequest> findById(int64_t requestId) const;
    [[nodiscard]] std::shared_ptr<AcquisitionRequest> approve(int64_t requestId);
    [[nodiscard]] std::shared_ptr<AcquisitionRequest> approve(int64_t requestId,
                                                              LibraryDate approvedOn);
    [[nodiscard]] std::shared_ptr<AcquisitionRequest> reject(int64_t requestId);
    [[nodiscard]] std::shared_ptr<AcquisitionRequest> markOrdered(int64_t requestId);
    [[nodiscard]] std::shared_ptr<AcquisitionRequest> receive(int64_t requestId,
                                                              LibraryDate receivedOn);
    [[nodiscard]] std::vector<std::shared_ptr<AcquisitionRequest>> requestsByStatus(
        AcquisitionStatus status) const;
    [[nodiscard]] std::vector<std::shared_ptr<AcquisitionRequest>> openRequests() const;
    [[nodiscard]] Money totalEstimatedCost() const;
    [[nodiscard]] std::size_t totalRequests() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<AcquisitionRequest>>& requests() const noexcept {
        return requests_;
    }

private:
    std::vector<std::shared_ptr<AcquisitionRequest>> requests_;
    int64_t nextRequestId_ = 1;
};

} // namespace library

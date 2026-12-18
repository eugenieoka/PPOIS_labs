#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "library/Enums.h"
#include "library/core/LibraryDate.h"
#include "library/core/Money.h"

namespace library {

class AcquisitionRequest {
public:
    AcquisitionRequest(int64_t requestId, std::string title, std::string authorName,
                       std::string publisherName, int quantity, Money estimatedCost,
                       int64_t requestedBy, LibraryDate requestedOn);

    [[nodiscard]] int64_t requestId() const noexcept { return requestId_; }
    [[nodiscard]] const std::string& title() const noexcept { return title_; }
    [[nodiscard]] const std::string& authorName() const noexcept { return authorName_; }
    [[nodiscard]] const std::string& publisherName() const noexcept { return publisherName_; }
    [[nodiscard]] int quantity() const noexcept { return quantity_; }
    [[nodiscard]] const Money& estimatedCost() const noexcept { return estimatedCost_; }
    [[nodiscard]] int64_t requestedBy() const noexcept { return requestedBy_; }
    [[nodiscard]] const LibraryDate& requestedOn() const noexcept { return requestedOn_; }
    [[nodiscard]] AcquisitionStatus status() const noexcept { return status_; }
    [[nodiscard]] const std::optional<LibraryDate>& approvedOn() const noexcept {
        return approvedOn_;
    }
    [[nodiscard]] const std::optional<LibraryDate>& receivedOn() const noexcept {
        return receivedOn_;
    }

    [[nodiscard]] bool isOpen() const noexcept;
    void approve(LibraryDate approvedOn);
    void markOrdered();
    void receive(LibraryDate receivedOn);
    void reject();
    [[nodiscard]] Money totalCost() const;
    [[nodiscard]] std::string summary() const;

private:
    int64_t requestId_ = 0;
    std::string title_;
    std::string authorName_;
    std::string publisherName_;
    int quantity_ = 0;
    Money estimatedCost_;
    int64_t requestedBy_ = 0;
    LibraryDate requestedOn_;
    AcquisitionStatus status_ = AcquisitionStatus::Requested;
    std::optional<LibraryDate> approvedOn_;
    std::optional<LibraryDate> receivedOn_;
};

} // namespace library

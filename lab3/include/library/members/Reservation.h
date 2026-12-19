#pragma once

#include <cstdint>

#include "library/Enums.h"
#include "library/core/LibraryDate.h"

namespace library {

class Reservation {
public:
    Reservation(int64_t reservationId, int64_t memberId, int64_t itemId, LibraryDate createdAt,
                LibraryDate expiresOn);

    [[nodiscard]] int64_t reservationId() const noexcept { return reservationId_; }
    [[nodiscard]] int64_t memberId() const noexcept { return memberId_; }
    [[nodiscard]] int64_t itemId() const noexcept { return itemId_; }
    [[nodiscard]] const LibraryDate& createdAt() const noexcept { return createdAt_; }
    [[nodiscard]] const LibraryDate& expiresOn() const noexcept { return expiresOn_; }
    [[nodiscard]] ReservationStatus status() const noexcept { return status_; }
    [[nodiscard]] bool isActive() const noexcept;

    void markReady();
    void fulfill();
    void cancel();
    [[nodiscard]] bool isExpiredOn(const LibraryDate& today) const noexcept;
    [[nodiscard]] bool expireIfDue(const LibraryDate& today) noexcept;

private:
    int64_t reservationId_ = 0;
    int64_t memberId_ = 0;
    int64_t itemId_ = 0;
    LibraryDate createdAt_;
    LibraryDate expiresOn_;
    ReservationStatus status_ = ReservationStatus::Pending;
};

} // namespace library

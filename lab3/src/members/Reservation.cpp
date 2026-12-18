#include "library/members/Reservation.h"

#include "library/exceptions/ReservationException.h"

namespace library {

Reservation::Reservation(int64_t reservationId, int64_t memberId, int64_t itemId,
                         LibraryDate createdAt, LibraryDate expiresOn)
    : reservationId_(reservationId),
      memberId_(memberId),
      itemId_(itemId),
      createdAt_(createdAt),
      expiresOn_(expiresOn) {
    if (reservationId_ <= 0 || memberId_ <= 0 || itemId_ <= 0) {
        throw ReservationException("Reservation ids must be positive");
    }
    if (expiresOn_.isBefore(createdAt_)) {
        throw ReservationException("Reservation expiration precedes creation date");
    }
}

bool Reservation::isActive() const noexcept {
    return status_ == ReservationStatus::Pending || status_ == ReservationStatus::Ready;
}

void Reservation::markReady() {
    if (status_ != ReservationStatus::Pending) {
        throw ReservationException("Only a pending reservation can become ready");
    }
    status_ = ReservationStatus::Ready;
}

void Reservation::fulfill() {
    if (!isActive()) {
        throw ReservationException("Reservation is not active");
    }
    status_ = ReservationStatus::Fulfilled;
}

void Reservation::cancel() {
    if (!isActive()) {
        throw ReservationException("Reservation is not active");
    }
    status_ = ReservationStatus::Cancelled;
}

bool Reservation::isExpiredOn(const LibraryDate& today) const noexcept {
    return isActive() && today.isAfter(expiresOn_);
}

bool Reservation::expireIfDue(const LibraryDate& today) noexcept {
    if (!isExpiredOn(today)) {
        return false;
    }
    status_ = ReservationStatus::Expired;
    return true;
}

} // namespace library

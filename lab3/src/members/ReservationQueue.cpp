#include "library/members/ReservationQueue.h"

#include "library/exceptions/ReservationException.h"

#include <utility>

namespace library {

void ReservationQueue::addReservation(std::shared_ptr<Reservation> reservation) {
    if (!reservation) {
        throw ReservationException("Reservation must not be null");
    }
    for (const auto& existing : reservations_) {
        if (existing->reservationId() == reservation->reservationId()) {
            throw ReservationException("Reservation id is already registered");
        }
    }
    if (hasActiveFor(reservation->memberId(), reservation->itemId())) {
        throw ReservationException("Member already has an active reservation for this item");
    }
    reservations_.push_back(std::move(reservation));
}

std::shared_ptr<Reservation> ReservationQueue::findById(int64_t reservationId) const {
    for (const auto& reservation : reservations_) {
        if (reservation->reservationId() == reservationId) {
            return reservation;
        }
    }
    throw ReservationException("Reservation not found: " + std::to_string(reservationId));
}

void ReservationQueue::cancel(int64_t reservationId) {
    findById(reservationId)->cancel();
}

std::shared_ptr<Reservation> ReservationQueue::markNextReady(int64_t itemId,
                                                             const LibraryDate& today) {
    static_cast<void>(expireDue(today));
    for (const auto& reservation : reservations_) {
        if (reservation->itemId() == itemId && reservation->status() == ReservationStatus::Pending) {
            reservation->markReady();
            return reservation;
        }
    }
    throw ReservationException("No pending reservation for item: " + std::to_string(itemId));
}

int ReservationQueue::expireDue(const LibraryDate& today) noexcept {
    int expiredCount = 0;
    for (const auto& reservation : reservations_) {
        if (reservation->expireIfDue(today)) {
            ++expiredCount;
        }
    }
    return expiredCount;
}

bool ReservationQueue::hasActiveFor(int64_t memberId, int64_t itemId) const noexcept {
    for (const auto& reservation : reservations_) {
        if (reservation->isActive() && reservation->memberId() == memberId &&
            reservation->itemId() == itemId) {
            return true;
        }
    }
    return false;
}

std::size_t ReservationQueue::activeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& reservation : reservations_) {
        if (reservation->isActive()) {
            ++count;
        }
    }
    return count;
}

} // namespace library

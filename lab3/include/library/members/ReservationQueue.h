#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "library/members/Reservation.h"

namespace library {

class ReservationQueue {
public:
    void addReservation(std::shared_ptr<Reservation> reservation);
    [[nodiscard]] std::shared_ptr<Reservation> findById(int64_t reservationId) const;
    void cancel(int64_t reservationId);
    [[nodiscard]] std::shared_ptr<Reservation> markNextReady(int64_t itemId,
                                                             const LibraryDate& today);
    [[nodiscard]] int expireDue(const LibraryDate& today) noexcept;
    [[nodiscard]] bool hasActiveFor(int64_t memberId, int64_t itemId) const noexcept;
    [[nodiscard]] std::size_t activeCount() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<Reservation>>& reservations() const noexcept {
        return reservations_;
    }

private:
    std::vector<std::shared_ptr<Reservation>> reservations_;
};

} // namespace library

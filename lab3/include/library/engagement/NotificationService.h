#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/circulation/Loan.h"
#include "library/engagement/Notification.h"
#include "library/members/Reservation.h"

namespace library {

class NotificationService {
public:
    [[nodiscard]] std::shared_ptr<Notification> send(int64_t memberId, NotificationType type,
                                                     std::string subject, std::string message,
                                                     LibraryDate createdOn);
    [[nodiscard]] std::shared_ptr<Notification> notifyDueSoon(const Loan& loan,
                                                              const LibraryDate& today,
                                                              int daysBefore);
    [[nodiscard]] std::shared_ptr<Notification> notifyOverdue(const Loan& loan,
                                                              const LibraryDate& today);
    [[nodiscard]] std::shared_ptr<Notification> notifyReservationReady(
        const Reservation& reservation, const LibraryDate& today);
    [[nodiscard]] std::vector<std::shared_ptr<Notification>> unreadFor(int64_t memberId) const;
    int markAllRead(int64_t memberId);
    [[nodiscard]] std::size_t totalSent() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<Notification>>& notifications() const noexcept {
        return notifications_;
    }

private:
    std::vector<std::shared_ptr<Notification>> notifications_;
    int64_t nextNotificationId_ = 1;
};

} // namespace library

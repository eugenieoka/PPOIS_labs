#include "library/engagement/NotificationService.h"

#include "library/exceptions/NotificationException.h"

#include <utility>

namespace library {

std::shared_ptr<Notification> NotificationService::send(int64_t memberId, NotificationType type,
                                                        std::string subject, std::string message,
                                                        LibraryDate createdOn) {
    const int64_t notificationId = nextNotificationId_;
    auto notification = std::make_shared<Notification>(notificationId, memberId, type,
                                                       std::move(subject), std::move(message),
                                                       createdOn);
    ++nextNotificationId_;
    notifications_.push_back(notification);
    return notification;
}

std::shared_ptr<Notification> NotificationService::notifyDueSoon(const Loan& loan,
                                                                 const LibraryDate& today,
                                                                 int daysBefore) {
    if (daysBefore < 0) {
        throw NotificationException("Days before due must not be negative");
    }
    if (!loan.isActive()) {
        throw NotificationException("Loan is not active");
    }
    const int daysLeft = today.daysUntil(loan.dueOn());
    if (daysLeft < 0 || daysLeft > daysBefore) {
        throw NotificationException("Loan is not due soon");
    }
    const std::string message = "Copy " + std::to_string(loan.copyId()) + " is due on " +
                                loan.dueOn().toString();
    return send(loan.memberId(), NotificationType::DueSoon, "Return soon", message, today);
}

std::shared_ptr<Notification> NotificationService::notifyOverdue(const Loan& loan,
                                                                 const LibraryDate& today) {
    if (!loan.isOverdueOn(today)) {
        throw NotificationException("Loan is not overdue");
    }
    const std::string message = "Copy " + std::to_string(loan.copyId()) + " is overdue by " +
                                std::to_string(loan.daysOverdueOn(today)) + " days";
    return send(loan.memberId(), NotificationType::Overdue, "Overdue loan", message, today);
}

std::shared_ptr<Notification> NotificationService::notifyReservationReady(
    const Reservation& reservation, const LibraryDate& today) {
    if (reservation.status() != ReservationStatus::Ready) {
        throw NotificationException("Reservation is not ready");
    }
    const std::string message = "Reserved item " + std::to_string(reservation.itemId()) +
                                " is ready for pickup";
    return send(reservation.memberId(), NotificationType::ReservationReady,
                "Reservation ready", message, today);
}

std::vector<std::shared_ptr<Notification>> NotificationService::unreadFor(int64_t memberId) const {
    std::vector<std::shared_ptr<Notification>> unread;
    for (const auto& notification : notifications_) {
        if (notification->memberId() == memberId && notification->isUnread()) {
            unread.push_back(notification);
        }
    }
    return unread;
}

int NotificationService::markAllRead(int64_t memberId) {
    int count = 0;
    for (const auto& notification : notifications_) {
        if (notification->memberId() == memberId && notification->isUnread()) {
            notification->markRead();
            ++count;
        }
    }
    return count;
}

std::size_t NotificationService::totalSent() const noexcept {
    return notifications_.size();
}

} // namespace library

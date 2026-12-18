#include "library/engagement/Notification.h"

#include "library/Constants.h"
#include "library/exceptions/NotificationException.h"

#include <utility>

namespace library {

Notification::Notification(int64_t notificationId, int64_t memberId, NotificationType type,
                           std::string subject, std::string message, LibraryDate createdOn)
    : notificationId_(notificationId),
      memberId_(memberId),
      type_(type),
      subject_(std::move(subject)),
      message_(std::move(message)),
      createdOn_(createdOn) {
    if (notificationId_ <= 0 || memberId_ <= 0) {
        throw NotificationException("Notification ids must be positive");
    }
    if (subject_.empty() || message_.empty()) {
        throw NotificationException("Notification requires subject and message");
    }
}

bool Notification::isUnread() const noexcept {
    return !read_;
}

bool Notification::isUrgent() const noexcept {
    return type_ == NotificationType::Overdue || type_ == NotificationType::FineIssued;
}

std::string Notification::preview() const {
    const std::size_t limit = static_cast<std::size_t>(constants::kNotificationPreviewLength);
    if (message_.size() <= limit) {
        return message_;
    }
    return message_.substr(0, limit) + "...";
}

void Notification::markRead() {
    if (read_) {
        throw NotificationException("Notification is already read");
    }
    read_ = true;
}

} // namespace library

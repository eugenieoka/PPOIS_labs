#pragma once

#include <cstdint>
#include <string>

#include "library/Enums.h"
#include "library/core/LibraryDate.h"

namespace library {

class Notification {
public:
    Notification(int64_t notificationId, int64_t memberId, NotificationType type,
                 std::string subject, std::string message, LibraryDate createdOn);

    [[nodiscard]] int64_t notificationId() const noexcept { return notificationId_; }
    [[nodiscard]] int64_t memberId() const noexcept { return memberId_; }
    [[nodiscard]] NotificationType type() const noexcept { return type_; }
    [[nodiscard]] const std::string& subject() const noexcept { return subject_; }
    [[nodiscard]] const std::string& message() const noexcept { return message_; }
    [[nodiscard]] const LibraryDate& createdOn() const noexcept { return createdOn_; }
    [[nodiscard]] bool read() const noexcept { return read_; }

    [[nodiscard]] bool isUnread() const noexcept;
    [[nodiscard]] bool isUrgent() const noexcept;
    [[nodiscard]] std::string preview() const;
    void markRead();

private:
    int64_t notificationId_ = 0;
    int64_t memberId_ = 0;
    NotificationType type_ = NotificationType::General;
    std::string subject_;
    std::string message_;
    LibraryDate createdOn_;
    bool read_ = false;
};

} // namespace library

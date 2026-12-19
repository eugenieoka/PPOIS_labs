#pragma once

#include <cstdint>
#include <string>

#include "library/Enums.h"
#include "library/core/LibraryDate.h"

namespace library {

class LibraryEvent {
public:
    LibraryEvent(int64_t eventId, EventType type, int64_t entityId, std::string description,
                 LibraryDate occurredOn);

    [[nodiscard]] int64_t eventId() const noexcept { return eventId_; }
    [[nodiscard]] EventType type() const noexcept { return type_; }
    [[nodiscard]] int64_t entityId() const noexcept { return entityId_; }
    [[nodiscard]] const std::string& description() const noexcept { return description_; }
    [[nodiscard]] const LibraryDate& occurredOn() const noexcept { return occurredOn_; }

    [[nodiscard]] bool matchesType(EventType type) const noexcept;
    [[nodiscard]] bool matchesEntity(int64_t entityId) const noexcept;
    [[nodiscard]] bool isMemberEvent() const noexcept;
    [[nodiscard]] bool isLoanEvent() const noexcept;
    [[nodiscard]] bool isFinancialEvent() const noexcept;
    [[nodiscard]] bool isReservationEvent() const noexcept;
    [[nodiscard]] bool isCopyEvent() const noexcept;
    [[nodiscard]] std::string summary() const;

private:
    int64_t eventId_ = 0;
    EventType type_ = EventType::MemberRegistered;
    int64_t entityId_ = 0;
    std::string description_;
    LibraryDate occurredOn_;
};

} // namespace library

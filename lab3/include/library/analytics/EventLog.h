#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/analytics/LibraryEvent.h"

namespace library {

class EventLog {
public:
    [[nodiscard]] std::shared_ptr<LibraryEvent> record(EventType type, int64_t entityId,
                                                       std::string description,
                                                       LibraryDate occurredOn);
    [[nodiscard]] std::shared_ptr<LibraryEvent> findById(int64_t eventId) const;
    [[nodiscard]] std::vector<std::shared_ptr<LibraryEvent>> eventsOfType(EventType type) const;
    [[nodiscard]] std::vector<std::shared_ptr<LibraryEvent>> eventsForEntity(
        int64_t entityId) const;
    [[nodiscard]] std::vector<std::shared_ptr<LibraryEvent>> recentEvents(std::size_t limit) const;
    [[nodiscard]] std::size_t countOfType(EventType type) const noexcept;
    [[nodiscard]] std::size_t totalEvents() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<LibraryEvent>>& events() const noexcept {
        return events_;
    }
    void clear() noexcept;

private:
    std::vector<std::shared_ptr<LibraryEvent>> events_;
    int64_t nextEventId_ = 1;
};

} // namespace library

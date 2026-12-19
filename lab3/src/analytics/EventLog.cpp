#include "library/analytics/EventLog.h"

#include "library/exceptions/InvalidEventException.h"

#include <utility>

namespace library {

std::shared_ptr<LibraryEvent> EventLog::record(EventType type, int64_t entityId,
                                               std::string description, LibraryDate occurredOn) {
    auto event = std::make_shared<LibraryEvent>(nextEventId_, type, entityId,
                                                std::move(description), occurredOn);
    ++nextEventId_;
    events_.push_back(event);
    return event;
}

std::shared_ptr<LibraryEvent> EventLog::findById(int64_t eventId) const {
    for (const auto& event : events_) {
        if (event->eventId() == eventId) {
            return event;
        }
    }
    throw InvalidEventException("Event not found: #" + std::to_string(eventId));
}

std::vector<std::shared_ptr<LibraryEvent>> EventLog::eventsOfType(EventType type) const {
    std::vector<std::shared_ptr<LibraryEvent>> matches;
    for (const auto& event : events_) {
        if (event->matchesType(type)) {
            matches.push_back(event);
        }
    }
    return matches;
}

std::vector<std::shared_ptr<LibraryEvent>> EventLog::eventsForEntity(int64_t entityId) const {
    std::vector<std::shared_ptr<LibraryEvent>> matches;
    for (const auto& event : events_) {
        if (event->matchesEntity(entityId)) {
            matches.push_back(event);
        }
    }
    return matches;
}

std::vector<std::shared_ptr<LibraryEvent>> EventLog::recentEvents(std::size_t limit) const {
    const std::size_t count = limit < events_.size() ? limit : events_.size();
    const std::size_t start = events_.size() - count;
    std::vector<std::shared_ptr<LibraryEvent>> recent;
    recent.reserve(count);
    for (std::size_t index = start; index < events_.size(); ++index) {
        recent.push_back(events_[index]);
    }
    return recent;
}

std::size_t EventLog::countOfType(EventType type) const noexcept {
    std::size_t count = 0;
    for (const auto& event : events_) {
        if (event->matchesType(type)) {
            ++count;
        }
    }
    return count;
}

std::size_t EventLog::totalEvents() const noexcept {
    return events_.size();
}

void EventLog::clear() noexcept {
    events_.clear();
}

} // namespace library

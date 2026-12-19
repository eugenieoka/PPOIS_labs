#include "library/analytics/LibraryEvent.h"

#include "library/exceptions/InvalidEventException.h"

#include <utility>

namespace library {

LibraryEvent::LibraryEvent(int64_t eventId, EventType type, int64_t entityId,
                           std::string description, LibraryDate occurredOn)
    : eventId_(eventId),
      type_(type),
      entityId_(entityId),
      description_(std::move(description)),
      occurredOn_(occurredOn) {
    if (eventId_ <= 0 || entityId_ <= 0) {
        throw InvalidEventException("Event ids must be positive");
    }
    if (description_.empty()) {
        throw InvalidEventException("Event description must not be empty");
    }
}

bool LibraryEvent::matchesType(EventType type) const noexcept {
    return type_ == type;
}

bool LibraryEvent::matchesEntity(int64_t entityId) const noexcept {
    return entityId_ == entityId;
}

bool LibraryEvent::isMemberEvent() const noexcept {
    return type_ == EventType::MemberRegistered;
}

bool LibraryEvent::isLoanEvent() const noexcept {
    return type_ == EventType::LoanCreated || type_ == EventType::LoanReturned ||
           type_ == EventType::LoanRenewed;
}

bool LibraryEvent::isFinancialEvent() const noexcept {
    return type_ == EventType::FineIssued || type_ == EventType::FinePaid;
}

bool LibraryEvent::isReservationEvent() const noexcept {
    return type_ == EventType::ReservationCreated || type_ == EventType::ReservationFulfilled;
}

bool LibraryEvent::isCopyEvent() const noexcept {
    return type_ == EventType::CopyAdded || type_ == EventType::CopySentToRepair;
}

std::string LibraryEvent::summary() const {
    return std::string(toString(type_)) + " #" + std::to_string(entityId_) + ": " +
           description_ + " @ " + occurredOn_.toString();
}

} // namespace library

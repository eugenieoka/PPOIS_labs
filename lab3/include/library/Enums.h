#pragma once

#include <cstdint>

namespace library {

enum class CopyCondition : uint8_t {
    New = 0,
    Good = 1,
    Worn = 2,
    Damaged = 3,
    Lost = 4
};

enum class CopyStatus : uint8_t {
    Available = 0,
    OnLoan = 1,
    InRepair = 2,
    Lost = 3,
    Withdrawn = 4
};

enum class MemberStatus : uint8_t {
    Active = 0,
    Suspended = 1,
    Expired = 2,
    Closed = 3
};

enum class LoanStatus : uint8_t {
    Active = 0,
    Returned = 1,
    Cancelled = 2
};

enum class ReservationStatus : uint8_t {
    Pending = 0,
    Ready = 1,
    Fulfilled = 2,
    Cancelled = 3,
    Expired = 4
};

enum class FineStatus : uint8_t {
    Outstanding = 0,
    Paid = 1,
    Waived = 2
};

enum class PaymentMethod : uint8_t {
    Cash = 0,
    Card = 1,
    Online = 2
};

enum class PaymentStatus : uint8_t {
    Pending = 0,
    Completed = 1,
    Refunded = 2,
    Failed = 3
};

enum class AcquisitionStatus : uint8_t {
    Requested = 0,
    Approved = 1,
    Ordered = 2,
    Received = 3,
    Rejected = 4
};

enum class NotificationType : uint8_t {
    General = 0,
    DueSoon = 1,
    Overdue = 2,
    ReservationReady = 3,
    FineIssued = 4
};

enum class EventType : uint8_t {
    MemberRegistered = 0,
    LoanCreated = 1,
    LoanReturned = 2,
    LoanRenewed = 3,
    FineIssued = 4,
    FinePaid = 5,
    ReservationCreated = 6,
    ReservationFulfilled = 7,
    CopyAdded = 8,
    CopySentToRepair = 9
};

[[nodiscard]] const char* toString(CopyCondition condition) noexcept;
[[nodiscard]] const char* toString(CopyStatus status) noexcept;
[[nodiscard]] const char* toString(MemberStatus status) noexcept;
[[nodiscard]] const char* toString(LoanStatus status) noexcept;
[[nodiscard]] const char* toString(ReservationStatus status) noexcept;
[[nodiscard]] const char* toString(FineStatus status) noexcept;
[[nodiscard]] const char* toString(PaymentMethod method) noexcept;
[[nodiscard]] const char* toString(PaymentStatus status) noexcept;
[[nodiscard]] const char* toString(AcquisitionStatus status) noexcept;
[[nodiscard]] const char* toString(NotificationType type) noexcept;
[[nodiscard]] const char* toString(EventType type) noexcept;

} // namespace library

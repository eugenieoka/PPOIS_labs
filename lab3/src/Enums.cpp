#include "library/Enums.h"

namespace library {

const char* toString(CopyCondition condition) noexcept {
    switch (condition) {
        case CopyCondition::New:
            return "New";
        case CopyCondition::Good:
            return "Good";
        case CopyCondition::Worn:
            return "Worn";
        case CopyCondition::Damaged:
            return "Damaged";
        case CopyCondition::Lost:
            return "Lost";
    }
    return "Unknown";
}

const char* toString(CopyStatus status) noexcept {
    switch (status) {
        case CopyStatus::Available:
            return "Available";
        case CopyStatus::OnLoan:
            return "OnLoan";
        case CopyStatus::InRepair:
            return "InRepair";
        case CopyStatus::Lost:
            return "Lost";
        case CopyStatus::Withdrawn:
            return "Withdrawn";
    }
    return "Unknown";
}

const char* toString(MemberStatus status) noexcept {
    switch (status) {
        case MemberStatus::Active:
            return "Active";
        case MemberStatus::Suspended:
            return "Suspended";
        case MemberStatus::Expired:
            return "Expired";
        case MemberStatus::Closed:
            return "Closed";
    }
    return "Unknown";
}

const char* toString(LoanStatus status) noexcept {
    switch (status) {
        case LoanStatus::Active:
            return "Active";
        case LoanStatus::Returned:
            return "Returned";
        case LoanStatus::Cancelled:
            return "Cancelled";
    }
    return "Unknown";
}

const char* toString(ReservationStatus status) noexcept {
    switch (status) {
        case ReservationStatus::Pending:
            return "Pending";
        case ReservationStatus::Ready:
            return "Ready";
        case ReservationStatus::Fulfilled:
            return "Fulfilled";
        case ReservationStatus::Cancelled:
            return "Cancelled";
        case ReservationStatus::Expired:
            return "Expired";
    }
    return "Unknown";
}

const char* toString(FineStatus status) noexcept {
    switch (status) {
        case FineStatus::Outstanding:
            return "Outstanding";
        case FineStatus::Paid:
            return "Paid";
        case FineStatus::Waived:
            return "Waived";
    }
    return "Unknown";
}

const char* toString(PaymentMethod method) noexcept {
    switch (method) {
        case PaymentMethod::Cash:
            return "Cash";
        case PaymentMethod::Card:
            return "Card";
        case PaymentMethod::Online:
            return "Online";
    }
    return "Unknown";
}

const char* toString(PaymentStatus status) noexcept {
    switch (status) {
        case PaymentStatus::Pending:
            return "Pending";
        case PaymentStatus::Completed:
            return "Completed";
        case PaymentStatus::Refunded:
            return "Refunded";
        case PaymentStatus::Failed:
            return "Failed";
    }
    return "Unknown";
}

const char* toString(AcquisitionStatus status) noexcept {
    switch (status) {
        case AcquisitionStatus::Requested:
            return "Requested";
        case AcquisitionStatus::Approved:
            return "Approved";
        case AcquisitionStatus::Ordered:
            return "Ordered";
        case AcquisitionStatus::Received:
            return "Received";
        case AcquisitionStatus::Rejected:
            return "Rejected";
    }
    return "Unknown";
}

const char* toString(NotificationType type) noexcept {
    switch (type) {
        case NotificationType::General:
            return "General";
        case NotificationType::DueSoon:
            return "DueSoon";
        case NotificationType::Overdue:
            return "Overdue";
        case NotificationType::ReservationReady:
            return "ReservationReady";
        case NotificationType::FineIssued:
            return "FineIssued";
    }
    return "Unknown";
}

const char* toString(EventType type) noexcept {
    switch (type) {
        case EventType::MemberRegistered:
            return "MemberRegistered";
        case EventType::LoanCreated:
            return "LoanCreated";
        case EventType::LoanReturned:
            return "LoanReturned";
        case EventType::LoanRenewed:
            return "LoanRenewed";
        case EventType::FineIssued:
            return "FineIssued";
        case EventType::FinePaid:
            return "FinePaid";
        case EventType::ReservationCreated:
            return "ReservationCreated";
        case EventType::ReservationFulfilled:
            return "ReservationFulfilled";
        case EventType::CopyAdded:
            return "CopyAdded";
        case EventType::CopySentToRepair:
            return "CopySentToRepair";
    }
    return "Unknown";
}

} // namespace library

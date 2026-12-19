#include "library/service/Library.h"

#include "library/exceptions/NotificationException.h"
#include "library/exceptions/ReservationException.h"

#include <utility>

namespace library {

Library::Library()
    : Library(FineSchedule(Money(constants::kDefaultDailyFineRate),
                           Money(constants::kDefaultMaxFine), constants::kDefaultGraceDays,
                           constants::kLostItemMultiplier)) {}

Library::Library(FineSchedule fineSchedule)
    : circulation_(inventory_), fineSchedule_(std::move(fineSchedule)) {}

void Library::addCatalogItem(std::shared_ptr<CatalogItem> item) {
    catalog_.addItem(std::move(item));
}

void Library::addCopy(std::shared_ptr<BookCopy> copy) {
    inventory_.registerCopy(copy);
    static_cast<void>(events_.record(EventType::CopyAdded, copy->copyId(), "Copy registered",
                                     copy->acquiredOn()));
}

void Library::registerMember(std::shared_ptr<Member> member) {
    members_.registerMember(member);
    static_cast<void>(events_.record(EventType::MemberRegistered, member->memberId(),
                                     "Member registered", member->registeredOn()));
}

void Library::suspendMember(int64_t memberId) {
    members_.suspendMember(memberId);
}

void Library::reinstateMember(int64_t memberId) {
    members_.reinstateMember(memberId);
}

std::shared_ptr<Loan> Library::checkoutCopy(int64_t copyId, int64_t memberId, LibraryDate today) {
    auto copy = inventory_.findCopy(copyId);
    auto member = members_.findById(memberId);
    auto loan = circulation_.checkout(std::move(copy), std::move(member), today);
    static_cast<void>(events_.record(EventType::LoanCreated, loan->loanId(),
                                     "Copy " + std::to_string(copyId) +
                                         " checked out to member " + std::to_string(memberId),
                                     today));
    return loan;
}

std::shared_ptr<Loan> Library::checkoutForReadingRoom(int64_t copyId, int64_t memberId,
                                                       LibraryDate today, std::string roomNumber) {
    auto copy = inventory_.findCopy(copyId);
    auto member = members_.findById(memberId);
    auto loan = circulation_.startReadingRoomLoan(std::move(copy), std::move(member), today,
                                                  std::move(roomNumber));
    static_cast<void>(events_.record(EventType::LoanCreated, loan->loanId(),
                                     "Reading room loan for copy " + std::to_string(copyId),
                                     today));
    return loan;
}

LibraryDate Library::renewLoan(int64_t loanId, LibraryDate today) {
    const LibraryDate newDue = circulation_.renewLoan(loanId, today);
    static_cast<void>(events_.record(EventType::LoanRenewed, loanId,
                                     "Loan renewed until " + newDue.toString(), today));
    return newDue;
}

std::shared_ptr<Fine> Library::returnLoan(int64_t loanId, LibraryDate today) {
    auto loan = circulation_.findLoan(loanId);
    const Money fineAmount = loan->calculateFine(fineSchedule_, today);
    circulation_.acceptReturn(loanId, today);
    static_cast<void>(events_.record(EventType::LoanReturned, loanId,
                                     "Copy " + std::to_string(loan->copyId()) +
                                         " returned by member " +
                                         std::to_string(loan->memberId()),
                                     today));
    if (fineAmount.isZero()) {
        return nullptr;
    }
    auto fine = fines_.issueFine(loan->memberId(), loanId, fineAmount, today);
    static_cast<void>(events_.record(EventType::FineIssued, fine->fineId(),
                                     "Fine issued for loan " + std::to_string(loanId), today));
    static_cast<void>(notifications_.send(
        loan->memberId(), NotificationType::FineIssued, "Fine issued",
        "Fine of " + fineAmount.format() + " issued for loan " + std::to_string(loanId), today));
    return fine;
}

std::shared_ptr<FeePayment> Library::payFine(int64_t fineId, const Money& amount,
                                             PaymentMethod method, LibraryDate paidOn) {
    auto payment = fines_.payFine(fineId, amount, method, paidOn);
    static_cast<void>(events_.record(EventType::FinePaid, fineId,
                                     "Fine paid via " + std::string(toString(method)), paidOn));
    return payment;
}

std::shared_ptr<Reservation> Library::requestReservation(int64_t memberId, int64_t itemId,
                                                          LibraryDate createdAt, int holdDays) {
    if (holdDays <= 0) {
        throw ReservationException("Reservation hold days must be positive");
    }
    static_cast<void>(members_.findById(memberId));
    static_cast<void>(catalog_.findById(itemId));
    int64_t nextReservationId = 1;
    for (const auto& existing : reservations_.reservations()) {
        if (existing->reservationId() >= nextReservationId) {
            nextReservationId = existing->reservationId() + 1;
        }
    }
    auto reservation = std::make_shared<Reservation>(nextReservationId, memberId, itemId, createdAt,
                                                     createdAt.addDays(holdDays));
    reservations_.addReservation(reservation);
    static_cast<void>(events_.record(EventType::ReservationCreated, reservation->reservationId(),
                                     "Item " + std::to_string(itemId) +
                                         " reserved by member " + std::to_string(memberId),
                                     createdAt));
    return reservation;
}

std::shared_ptr<Reservation> Library::markReservationReady(int64_t reservationId,
                                                            LibraryDate today) {
    auto reservation = reservations_.findById(reservationId);
    static_cast<void>(reservations_.expireDue(today));
    reservation->markReady();
    static_cast<void>(notifications_.notifyReservationReady(*reservation, today));
    return reservation;
}

void Library::cancelReservation(int64_t reservationId) {
    reservations_.cancel(reservationId);
}

void Library::hireStaff(std::shared_ptr<Librarian> librarian) {
    staff_.hire(std::move(librarian));
}

std::shared_ptr<BookReview> Library::submitReview(int64_t memberId, int64_t itemId, int rating,
                                                  std::string comment, LibraryDate submittedOn) {
    static_cast<void>(members_.findById(memberId));
    static_cast<void>(catalog_.findById(itemId));
    return reviews_.submitReview(memberId, itemId, rating, std::move(comment), submittedOn);
}

std::shared_ptr<AcquisitionRequest> Library::requestAcquisition(
    std::string title, std::string authorName, std::string publisherName, int quantity,
    Money estimatedCost, int64_t requestedBy, LibraryDate requestedOn) {
    static_cast<void>(staff_.findById(requestedBy));
    return acquisitions_.submitRequest(std::move(title), std::move(authorName),
                                       std::move(publisherName), quantity,
                                       std::move(estimatedCost), requestedBy, requestedOn);
}

int Library::notifyDueSoonLoans(const LibraryDate& today, int daysBefore) {
    if (daysBefore < 0) {
        throw NotificationException("Days before due must not be negative");
    }
    int count = 0;
    for (const auto& loan : circulation_.activeLoans()) {
        const int daysLeft = today.daysUntil(loan->dueOn());
        if (daysLeft >= 0 && daysLeft <= daysBefore) {
            static_cast<void>(notifications_.notifyDueSoon(*loan, today, daysBefore));
            ++count;
        }
    }
    return count;
}

int Library::notifyOverdueLoans(const LibraryDate& today) {
    int count = 0;
    for (const auto& loan : circulation_.overdueLoans(today)) {
        static_cast<void>(notifications_.notifyOverdue(*loan, today));
        ++count;
    }
    return count;
}

LibraryReport Library::buildReport(std::string title, LibraryDate generatedOn) const {
    return LibraryReport::generate(std::move(title), generatedOn, catalog_, inventory_,
                                   circulation_, fines_, members_);
}

} // namespace library

#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "library/Constants.h"
#include "library/analytics/EventLog.h"
#include "library/analytics/LibraryReport.h"
#include "library/catalog/CatalogItem.h"
#include "library/catalog/LibraryCatalog.h"
#include "library/circulation/CirculationDesk.h"
#include "library/circulation/FeePayment.h"
#include "library/circulation/Fine.h"
#include "library/circulation/FineLedger.h"
#include "library/circulation/FineSchedule.h"
#include "library/circulation/Loan.h"
#include "library/engagement/AcquisitionRequest.h"
#include "library/engagement/AcquisitionsDesk.h"
#include "library/engagement/BookReview.h"
#include "library/engagement/Notification.h"
#include "library/engagement/NotificationService.h"
#include "library/engagement/ReviewCollector.h"
#include "library/inventory/BookCopy.h"
#include "library/inventory/InventoryRegistry.h"
#include "library/members/Member.h"
#include "library/members/MemberRegistry.h"
#include "library/members/Reservation.h"
#include "library/members/ReservationQueue.h"
#include "library/staff/Librarian.h"
#include "library/staff/StaffDirectory.h"

namespace library {

class Library {
public:
    Library();
    explicit Library(FineSchedule fineSchedule);

    void addCatalogItem(std::shared_ptr<CatalogItem> item);
    void addCopy(std::shared_ptr<BookCopy> copy);
    void registerMember(std::shared_ptr<Member> member);
    void suspendMember(int64_t memberId);
    void reinstateMember(int64_t memberId);

    [[nodiscard]] std::shared_ptr<Loan> checkoutCopy(int64_t copyId, int64_t memberId,
                                                     LibraryDate today);
    [[nodiscard]] std::shared_ptr<Loan> checkoutForReadingRoom(int64_t copyId, int64_t memberId,
                                                               LibraryDate today,
                                                               std::string roomNumber);
    [[nodiscard]] LibraryDate renewLoan(int64_t loanId, LibraryDate today);
    [[nodiscard]] std::shared_ptr<Fine> returnLoan(int64_t loanId, LibraryDate today);
    [[nodiscard]] std::shared_ptr<FeePayment> payFine(int64_t fineId, const Money& amount,
                                                      PaymentMethod method, LibraryDate paidOn);

    [[nodiscard]] std::shared_ptr<Reservation> requestReservation(
        int64_t memberId, int64_t itemId, LibraryDate createdAt,
        int holdDays = constants::kMaxReservationHoldDays);
    [[nodiscard]] std::shared_ptr<Reservation> markReservationReady(int64_t reservationId,
                                                                    LibraryDate today);
    void cancelReservation(int64_t reservationId);

    void hireStaff(std::shared_ptr<Librarian> librarian);
    [[nodiscard]] std::shared_ptr<BookReview> submitReview(int64_t memberId, int64_t itemId,
                                                           int rating, std::string comment,
                                                           LibraryDate submittedOn);
    [[nodiscard]] std::shared_ptr<AcquisitionRequest> requestAcquisition(
        std::string title, std::string authorName, std::string publisherName, int quantity,
        Money estimatedCost, int64_t requestedBy, LibraryDate requestedOn);

    [[nodiscard]] int notifyDueSoonLoans(const LibraryDate& today, int daysBefore);
    [[nodiscard]] int notifyOverdueLoans(const LibraryDate& today);
    [[nodiscard]] LibraryReport buildReport(std::string title, LibraryDate generatedOn) const;

    [[nodiscard]] LibraryCatalog& catalog() noexcept { return catalog_; }
    [[nodiscard]] const LibraryCatalog& catalog() const noexcept { return catalog_; }
    [[nodiscard]] InventoryRegistry& inventory() noexcept { return inventory_; }
    [[nodiscard]] const InventoryRegistry& inventory() const noexcept { return inventory_; }
    [[nodiscard]] MemberRegistry& members() noexcept { return members_; }
    [[nodiscard]] const MemberRegistry& members() const noexcept { return members_; }
    [[nodiscard]] ReservationQueue& reservations() noexcept { return reservations_; }
    [[nodiscard]] const ReservationQueue& reservations() const noexcept { return reservations_; }
    [[nodiscard]] CirculationDesk& circulation() noexcept { return circulation_; }
    [[nodiscard]] const CirculationDesk& circulation() const noexcept { return circulation_; }
    [[nodiscard]] FineLedger& fines() noexcept { return fines_; }
    [[nodiscard]] const FineLedger& fines() const noexcept { return fines_; }
    [[nodiscard]] const FineSchedule& fineSchedule() const noexcept { return fineSchedule_; }
    [[nodiscard]] StaffDirectory& staff() noexcept { return staff_; }
    [[nodiscard]] const StaffDirectory& staff() const noexcept { return staff_; }
    [[nodiscard]] NotificationService& notifications() noexcept { return notifications_; }
    [[nodiscard]] const NotificationService& notifications() const noexcept {
        return notifications_;
    }
    [[nodiscard]] ReviewCollector& reviews() noexcept { return reviews_; }
    [[nodiscard]] const ReviewCollector& reviews() const noexcept { return reviews_; }
    [[nodiscard]] AcquisitionsDesk& acquisitions() noexcept { return acquisitions_; }
    [[nodiscard]] const AcquisitionsDesk& acquisitions() const noexcept { return acquisitions_; }
    [[nodiscard]] EventLog& events() noexcept { return events_; }
    [[nodiscard]] const EventLog& events() const noexcept { return events_; }

private:
    LibraryCatalog catalog_;
    InventoryRegistry inventory_;
    MemberRegistry members_;
    ReservationQueue reservations_;
    CirculationDesk circulation_;
    FineLedger fines_;
    FineSchedule fineSchedule_;
    StaffDirectory staff_;
    NotificationService notifications_;
    ReviewCollector reviews_;
    AcquisitionsDesk acquisitions_;
    EventLog events_;
};

} // namespace library

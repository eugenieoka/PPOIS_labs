#include "TestHelpers.h"

#include <gtest/gtest.h>

#include <memory>

#include "library/Enums.h"
#include "library/exceptions/InvalidRatingException.h"
#include "library/exceptions/ItemNotFoundException.h"
#include "library/exceptions/MemberNotFoundException.h"
#include "library/exceptions/NotificationException.h"
#include "library/exceptions/ReservationException.h"
#include "library/exceptions/StaffNotFoundException.h"
#include "library/service/Library.h"
#include "library/staff/ChiefLibrarian.h"

namespace {

using namespace library;
using namespace library::test;

void prepareOneCopyLibrary(Library& library) {
    library.addCatalogItem(book(1));
    library.addCopy(bookCopy(1, 1, "INV-1"));
    library.registerMember(adultMember(1));
}

TEST(LibraryTest, ConfiguresSubsystemsAndExposesAccessors) {
    Library library;
    const Library& view = library;

    EXPECT_EQ(library.catalog().totalItems(), 0U);
    EXPECT_EQ(library.inventory().totalCopies(), 0U);
    EXPECT_EQ(library.members().totalMembers(), 0U);
    EXPECT_EQ(library.reservations().activeCount(), 0U);
    EXPECT_EQ(library.circulation().totalLoans(), 0U);
    EXPECT_EQ(library.fines().fines().size(), 0U);
    EXPECT_EQ(library.staff().totalStaff(), 0U);
    EXPECT_EQ(library.notifications().totalSent(), 0U);
    EXPECT_EQ(library.reviews().totalReviews(), 0U);
    EXPECT_EQ(library.acquisitions().totalRequests(), 0U);
    EXPECT_EQ(library.events().totalEvents(), 0U);
    EXPECT_DOUBLE_EQ(library.fineSchedule().dailyRate().amount(),
                     constants::kDefaultDailyFineRate);

    EXPECT_EQ(view.catalog().totalItems(), 0U);
    EXPECT_EQ(view.inventory().totalCopies(), 0U);
    EXPECT_EQ(view.members().totalMembers(), 0U);
    EXPECT_EQ(view.reservations().activeCount(), 0U);
    EXPECT_EQ(view.circulation().totalLoans(), 0U);
    EXPECT_EQ(view.fines().fines().size(), 0U);
    EXPECT_EQ(view.staff().totalStaff(), 0U);
    EXPECT_EQ(view.notifications().totalSent(), 0U);
    EXPECT_EQ(view.reviews().totalReviews(), 0U);
    EXPECT_EQ(view.acquisitions().totalRequests(), 0U);
    EXPECT_EQ(view.events().totalEvents(), 0U);

    Library custom(FineSchedule(money(20.0), money(100.0), 0, 2.0));
    EXPECT_EQ(custom.fineSchedule().dailyRate().amount(), 20.0);
    EXPECT_EQ(custom.fineSchedule().maxFine().amount(), 100.0);
    EXPECT_EQ(custom.fineSchedule().graceDays(), 0);
    EXPECT_DOUBLE_EQ(custom.fineSchedule().lostItemMultiplier(), 2.0);
}

TEST(LibraryTest, RegistersEntitiesAndProcessesHomeLoan) {
    Library library;
    prepareOneCopyLibrary(library);

    EXPECT_EQ(library.catalog().totalItems(), 1U);
    EXPECT_EQ(library.inventory().totalCopies(), 1U);
    EXPECT_EQ(library.members().totalMembers(), 1U);
    EXPECT_EQ(library.events().totalEvents(), 2U);
    EXPECT_EQ(library.events().findById(1)->type(), EventType::CopyAdded);
    EXPECT_EQ(library.events().findById(1)->entityId(), 1);
    EXPECT_EQ(library.events().findById(2)->type(), EventType::MemberRegistered);
    EXPECT_EQ(library.events().findById(2)->entityId(), 1);

    const auto loan = library.checkoutCopy(1, 1, date(1, 11, 2026));
    ASSERT_NE(loan, nullptr);
    EXPECT_EQ(loan->loanType(), "HomeLoan");
    EXPECT_EQ(library.inventory().findCopy(1)->status(), CopyStatus::OnLoan);
    EXPECT_EQ(library.events().totalEvents(), 3U);
    EXPECT_EQ(library.events().findById(3)->type(), EventType::LoanCreated);
    EXPECT_EQ(library.events().findById(3)->entityId(), loan->loanId());

    EXPECT_EQ(library.renewLoan(1, date(5, 11, 2026)).toString(), "22.11.2026");
    EXPECT_EQ(library.events().findById(4)->type(), EventType::LoanRenewed);

    EXPECT_EQ(library.returnLoan(1, date(10, 11, 2026)), nullptr);
    EXPECT_EQ(library.inventory().findCopy(1)->status(), CopyStatus::Available);
    EXPECT_EQ(library.fines().fines().size(), 0U);
    EXPECT_EQ(library.events().findById(5)->type(), EventType::LoanReturned);
    EXPECT_EQ(library.notifications().totalSent(), 0U);

    library.suspendMember(1);
    EXPECT_EQ(library.members().findById(1)->status(), MemberStatus::Suspended);
    library.reinstateMember(1);
    EXPECT_EQ(library.members().findById(1)->status(), MemberStatus::Active);
}

TEST(LibraryTest, HandlesReadingRoomLoanOverdueFineAndPayment) {
    Library library;
    prepareOneCopyLibrary(library);

    const auto loan = library.checkoutForReadingRoom(1, 1, date(1, 11, 2026), "R-1");
    ASSERT_NE(loan, nullptr);
    EXPECT_EQ(loan->loanType(), "ReadingRoomLoan");
    EXPECT_EQ(loan->dueOn().toString(), "02.11.2026");
    const auto roomLoan = std::dynamic_pointer_cast<ReadingRoomLoan>(loan);
    ASSERT_NE(roomLoan, nullptr);
    EXPECT_EQ(roomLoan->roomNumber(), "R-1");
    EXPECT_EQ(library.events().findById(3)->type(), EventType::LoanCreated);

    const auto fine = library.returnLoan(loan->loanId(), date(6, 11, 2026));
    ASSERT_NE(fine, nullptr);
    EXPECT_EQ(fine->amount().amount(), 30.0);
    EXPECT_EQ(library.fines().fines().size(), 1U);
    EXPECT_EQ(library.notifications().totalSent(), 1U);
    EXPECT_EQ(library.notifications().notifications().front()->type(),
              NotificationType::FineIssued);
    EXPECT_EQ(library.events().totalEvents(), 5U);
    EXPECT_EQ(library.events().findById(4)->type(), EventType::LoanReturned);
    EXPECT_EQ(library.events().findById(5)->type(), EventType::FineIssued);

    const auto payment =
        library.payFine(fine->fineId(), money(30.0), PaymentMethod::Card, date(7, 11, 2026));
    ASSERT_NE(payment, nullptr);
    EXPECT_EQ(payment->status(), PaymentStatus::Completed);
    EXPECT_EQ(library.fines().totalCollected().amount(), 30.0);
    EXPECT_EQ(library.events().findById(6)->type(), EventType::FinePaid);
}

TEST(LibraryTest, ManagesReservations) {
    Library library;
    library.addCatalogItem(book(1));
    library.registerMember(adultMember(1));

    const auto first = library.requestReservation(1, 1, date(1, 11, 2026));
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->reservationId(), 1);
    EXPECT_EQ(first->status(), ReservationStatus::Pending);
    EXPECT_EQ(first->expiresOn().toString(), "04.11.2026");
    EXPECT_EQ(library.reservations().activeCount(), 1U);
    EXPECT_EQ(library.events().totalEvents(), 2U);
    EXPECT_EQ(library.events().findById(2)->type(), EventType::ReservationCreated);

    EXPECT_THROW(static_cast<void>(library.requestReservation(1, 1, date(2, 11, 2026))),
                 ReservationException);
    EXPECT_THROW(static_cast<void>(library.requestReservation(1, 1, date(1, 11, 2026), 0)),
                 ReservationException);
    EXPECT_THROW(static_cast<void>(library.requestReservation(99, 1, date(1, 11, 2026))),
                 MemberNotFoundException);
    EXPECT_THROW(static_cast<void>(library.requestReservation(1, 99, date(1, 11, 2026))),
                 ItemNotFoundException);

    const auto ready = library.markReservationReady(1, date(2, 11, 2026));
    EXPECT_EQ(ready->status(), ReservationStatus::Ready);
    EXPECT_EQ(library.notifications().totalSent(), 1U);
    EXPECT_EQ(library.notifications().notifications().front()->type(),
              NotificationType::ReservationReady);
    EXPECT_THROW(static_cast<void>(library.markReservationReady(1, date(3, 11, 2026))),
                 ReservationException);

    library.addCatalogItem(periodical(2));
    const auto second = library.requestReservation(1, 2, date(1, 11, 2026), 1);
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->reservationId(), 2);
    EXPECT_THROW(static_cast<void>(library.markReservationReady(2, date(5, 11, 2026))),
                 ReservationException);
    EXPECT_EQ(second->status(), ReservationStatus::Expired);

    const auto third = library.requestReservation(1, 2, date(5, 11, 2026), 1);
    ASSERT_NE(third, nullptr);
    EXPECT_EQ(third->reservationId(), 3);
    library.cancelReservation(3);
    EXPECT_EQ(third->status(), ReservationStatus::Cancelled);
    EXPECT_THROW(library.cancelReservation(3), ReservationException);
    EXPECT_THROW(static_cast<void>(library.markReservationReady(99, date(5, 11, 2026))),
                 ReservationException);
}

TEST(LibraryTest, ManagesStaffReviewsAndAcquisitions) {
    Library library;
    library.hireStaff(cataloguer(1));
    library.hireStaff(chiefLibrarian(3, "Acquisitions"));
    library.addCatalogItem(book(1));
    library.registerMember(adultMember(1));

    EXPECT_EQ(library.staff().totalStaff(), 2U);
    const auto review = library.submitReview(1, 1, 5, "Great", date());
    ASSERT_NE(review, nullptr);
    EXPECT_EQ(review->reviewId(), 1);
    EXPECT_EQ(library.reviews().totalReviews(), 1U);
    EXPECT_THROW(static_cast<void>(library.submitReview(99, 1, 5, "Great", date())),
                 MemberNotFoundException);
    EXPECT_THROW(static_cast<void>(library.submitReview(1, 99, 5, "Great", date())),
                 ItemNotFoundException);
    EXPECT_THROW(static_cast<void>(library.submitReview(1, 1, 0, "Great", date())),
                 InvalidRatingException);

    const auto request = library.requestAcquisition("New Book", "Author", "Publisher", 2,
                                                    money(100.0), 3, date(1, 11, 2026));
    ASSERT_NE(request, nullptr);
    EXPECT_EQ(request->requestId(), 1);
    EXPECT_EQ(library.acquisitions().totalRequests(), 1U);
    EXPECT_THROW(static_cast<void>(library.requestAcquisition(
                     "New Book", "Author", "Publisher", 2, money(100.0), 99, date(1, 11, 2026))),
                 StaffNotFoundException);
}

TEST(LibraryTest, SendsDueSoonAndOverdueNotifications) {
    Library library;
    prepareOneCopyLibrary(library);
    const auto loan = library.checkoutCopy(1, 1, date(1, 11, 2026));
    ASSERT_NE(loan, nullptr);

    EXPECT_EQ(library.notifyDueSoonLoans(date(10, 11, 2026), 5), 1);
    EXPECT_EQ(library.notifyDueSoonLoans(date(10, 11, 2026), 4), 0);
    EXPECT_EQ(library.notifyDueSoonLoans(date(1, 11, 2026), 3), 0);
    EXPECT_THROW(static_cast<void>(library.notifyDueSoonLoans(date(10, 11, 2026), -1)),
                 NotificationException);
    EXPECT_EQ(library.notifications().notifications().front()->type(),
              NotificationType::DueSoon);

    EXPECT_EQ(library.notifyOverdueLoans(date(15, 11, 2026)), 0);
    EXPECT_EQ(library.notifyOverdueLoans(date(18, 11, 2026)), 1);
    EXPECT_EQ(library.notifications().totalSent(), 2U);
    EXPECT_EQ(library.notifications().notifications().back()->type(),
              NotificationType::Overdue);
}

TEST(LibraryTest, RejectsInvalidCheckoutReferences) {
    Library library;
    EXPECT_THROW(static_cast<void>(library.checkoutCopy(1, 1, date())), ItemNotFoundException);
    library.addCopy(bookCopy(1, 1, "INV-1"));
    EXPECT_THROW(static_cast<void>(library.checkoutCopy(1, 1, date())), MemberNotFoundException);
}

TEST(LibraryTest, BuildsReportFromSubsystems) {
    Library library;
    library.addCatalogItem(book(1));
    library.addCatalogItem(periodical(2));
    library.addCopy(bookCopy(1, 1, "INV-1"));
    library.addCopy(bookCopy(2, 1, "INV-2"));
    library.registerMember(adultMember(1));

    const auto report = library.buildReport("Service report", date(18, 11, 2026));
    EXPECT_EQ(report.title(), "Service report");
    EXPECT_EQ(report.generatedOn().toString(), "18.11.2026");
    EXPECT_EQ(report.collection().catalogItems(), 2U);
    EXPECT_EQ(report.collection().totalCopies(), 2U);
    EXPECT_EQ(report.collection().availableCopies(), 2U);
    EXPECT_EQ(report.circulation().totalLoans(), 0U);
    EXPECT_EQ(report.totalMembers(), 1U);
    EXPECT_EQ(report.activeMembers(), 1U);
    EXPECT_TRUE(report.isHealthy());
}

} // namespace

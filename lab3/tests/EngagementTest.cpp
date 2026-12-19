#include "TestHelpers.h"

#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "library/Enums.h"
#include "library/engagement/AcquisitionRequest.h"
#include "library/engagement/AcquisitionsDesk.h"
#include "library/engagement/BookReview.h"
#include "library/engagement/Notification.h"
#include "library/engagement/NotificationService.h"
#include "library/engagement/ReviewCollector.h"
#include "library/exceptions/AcquisitionException.h"
#include "library/exceptions/InvalidRatingException.h"
#include "library/exceptions/InvalidReviewException.h"
#include "library/exceptions/NotificationException.h"

namespace {

using namespace library;
using namespace library::test;

TEST(BookReviewTest, ExposesReviewDataAndPositiveFlag) {
    BookReview review(1, 2, 3, 5, "Great book", date());

    EXPECT_EQ(review.reviewId(), 1);
    EXPECT_EQ(review.memberId(), 2);
    EXPECT_EQ(review.itemId(), 3);
    EXPECT_EQ(review.rating(), 5);
    EXPECT_EQ(review.comment(), "Great book");
    EXPECT_EQ(review.submittedOn().toString(), "15.11.2026");
    EXPECT_TRUE(review.isPositive());
    EXPECT_TRUE(review.matchesItem(3));
    EXPECT_FALSE(review.matchesItem(4));
    EXPECT_EQ(review.summary(), "Review #1: 5/5 - Great book");

    review.updateRating(3);
    EXPECT_EQ(review.rating(), 3);
    EXPECT_FALSE(review.isPositive());
    review.updateRating(4);
    EXPECT_TRUE(review.isPositive());
}

TEST(BookReviewTest, RejectsInvalidIdsRatingAndComment) {
    EXPECT_THROW(BookReview(0, 1, 1, 5, "Great", date()), InvalidReviewException);
    EXPECT_THROW(BookReview(1, 0, 1, 5, "Great", date()), InvalidReviewException);
    EXPECT_THROW(BookReview(1, 1, 0, 5, "Great", date()), InvalidReviewException);
    EXPECT_THROW(BookReview(1, 1, 1, 0, "Great", date()), InvalidRatingException);
    EXPECT_THROW(BookReview(1, 1, 1, 6, "Great", date()), InvalidRatingException);
    EXPECT_THROW(BookReview(1, 1, 1, 5, "", date()), InvalidReviewException);
    EXPECT_THROW(BookReview(1, 1, 1, 5, std::string(501, 'x'), date()), InvalidReviewException);

    BookReview review = *bookReview();
    EXPECT_THROW(review.updateRating(0), InvalidRatingException);
    EXPECT_THROW(review.updateRating(6), InvalidRatingException);
}

TEST(NotificationTest, CreatesUnreadNotificationAndMarksRead) {
    const auto value = notification(1, 2, NotificationType::General, "Hello", "Short message");

    EXPECT_EQ(value->notificationId(), 1);
    EXPECT_EQ(value->memberId(), 2);
    EXPECT_EQ(value->type(), NotificationType::General);
    EXPECT_EQ(value->subject(), "Hello");
    EXPECT_EQ(value->message(), "Short message");
    EXPECT_EQ(value->createdOn().toString(), "15.11.2026");
    EXPECT_FALSE(value->read());
    EXPECT_TRUE(value->isUnread());
    EXPECT_FALSE(value->isUrgent());
    EXPECT_EQ(value->preview(), "Short message");

    value->markRead();
    EXPECT_TRUE(value->read());
    EXPECT_FALSE(value->isUnread());
    EXPECT_THROW(value->markRead(), NotificationException);
}

TEST(NotificationTest, IdentifiesUrgentTypesAndTruncatesPreview) {
    const auto overdue = notification(1, 1, NotificationType::Overdue, "Subject",
                                      std::string(50, 'x'));
    EXPECT_TRUE(overdue->isUrgent());
    EXPECT_EQ(overdue->preview(), std::string(40, 'x') + "...");

    const auto fine = notification(2, 1, NotificationType::FineIssued, "Subject", "Message");
    EXPECT_TRUE(fine->isUrgent());

    const auto dueSoon = notification(3, 1, NotificationType::DueSoon, "Subject", "Message");
    EXPECT_FALSE(dueSoon->isUrgent());
}

TEST(NotificationTest, RejectsInvalidNotificationData) {
    EXPECT_THROW(notification(0, 1), NotificationException);
    EXPECT_THROW(notification(1, 0), NotificationException);
    EXPECT_THROW(notification(1, 1, NotificationType::General, "", "Message"),
                 NotificationException);
    EXPECT_THROW(notification(1, 1, NotificationType::General, "Subject", ""),
                 NotificationException);
}

TEST(NotificationServiceTest, SendsAndTracksNotificationsPerMember) {
    NotificationService service;

    const auto first = service.send(1, NotificationType::General, "Hello", "First message", date());
    const auto second = service.send(1, NotificationType::DueSoon, "Reminder", "Second message",
                                     date());
    const auto third = service.send(2, NotificationType::General, "Hello", "Third message", date());

    EXPECT_EQ(first->notificationId(), 1);
    EXPECT_EQ(second->notificationId(), 2);
    EXPECT_EQ(third->notificationId(), 3);
    EXPECT_EQ(service.totalSent(), 3U);
    EXPECT_EQ(service.notifications().size(), 3U);
    EXPECT_EQ(service.unreadFor(1).size(), 2U);
    EXPECT_TRUE(service.unreadFor(3).empty());
    EXPECT_EQ(service.markAllRead(1), 2);
    EXPECT_TRUE(service.unreadFor(1).empty());
    EXPECT_EQ(service.markAllRead(1), 0);
    EXPECT_EQ(service.unreadFor(2).size(), 1U);
    EXPECT_TRUE(first->read());

    EXPECT_THROW(static_cast<void>(service.send(0, NotificationType::General, "Subject", "Message",
                                                date())),
                 NotificationException);
    const auto fourth = service.send(3, NotificationType::General, "Subject", "Message", date());
    EXPECT_EQ(fourth->notificationId(), 4);
}

TEST(NotificationServiceTest, CreatesDueSoonNotification) {
    NotificationService service;
    const auto loan = homeLoan(1, date(1, 11, 2026), date(15, 11, 2026));

    const auto sent = service.notifyDueSoon(*loan, date(10, 11, 2026), 5);
    EXPECT_EQ(sent->type(), NotificationType::DueSoon);
    EXPECT_EQ(sent->memberId(), loan->memberId());
    EXPECT_EQ(sent->subject(), "Return soon");
    EXPECT_EQ(sent->message(), "Copy 1 is due on 15.11.2026");
    EXPECT_EQ(sent->createdOn().toString(), "10.11.2026");

    EXPECT_THROW(static_cast<void>(service.notifyDueSoon(*loan, date(10, 11, 2026), 4)),
                 NotificationException);
    EXPECT_THROW(static_cast<void>(service.notifyDueSoon(*loan, date(16, 11, 2026), 5)),
                 NotificationException);
    EXPECT_THROW(static_cast<void>(service.notifyDueSoon(*loan, date(10, 11, 2026), -1)),
                 NotificationException);

    const auto returned = homeLoan(2, date(1, 11, 2026), date(15, 11, 2026));
    returned->markReturned(date(5, 11, 2026));
    EXPECT_THROW(static_cast<void>(service.notifyDueSoon(*returned, date(10, 11, 2026), 5)),
                 NotificationException);
    EXPECT_EQ(service.totalSent(), 1U);
}

TEST(NotificationServiceTest, CreatesOverdueAndReservationReadyNotifications) {
    NotificationService service;
    const auto loan = homeLoan(1, date(1, 11, 2026), date(15, 11, 2026));

    EXPECT_THROW(static_cast<void>(service.notifyOverdue(*loan, date(15, 11, 2026))),
                 NotificationException);
    const auto overdue = service.notifyOverdue(*loan, date(18, 11, 2026));
    EXPECT_EQ(overdue->type(), NotificationType::Overdue);
    EXPECT_EQ(overdue->subject(), "Overdue loan");
    EXPECT_EQ(overdue->message(), "Copy 1 is overdue by 3 days");

    const auto reserved = reservation(1, 1, 1, date(1, 11, 2026), date(5, 11, 2026));
    EXPECT_THROW(static_cast<void>(service.notifyReservationReady(*reserved, date(10, 11, 2026))),
                 NotificationException);
    reserved->markReady();
    const auto ready = service.notifyReservationReady(*reserved, date(10, 11, 2026));
    EXPECT_EQ(ready->type(), NotificationType::ReservationReady);
    EXPECT_EQ(ready->memberId(), reserved->memberId());
    EXPECT_EQ(ready->subject(), "Reservation ready");
    EXPECT_EQ(ready->message(), "Reserved item 1 is ready for pickup");
    EXPECT_EQ(service.totalSent(), 2U);
}

TEST(ReviewCollectorTest, SubmitsFindsAndFiltersReviews) {
    ReviewCollector collector;

    EXPECT_EQ(collector.totalReviews(), 0U);
    EXPECT_TRUE(collector.reviews().empty());
    EXPECT_TRUE(collector.reviewsForItem(10).empty());
    EXPECT_TRUE(collector.reviewsByMember(1).empty());
    EXPECT_DOUBLE_EQ(collector.averageRatingFor(10), 0.0);
    EXPECT_TRUE(collector.positiveReviewsFor(10).empty());

    const auto first = collector.submitReview(1, 10, 5, "Great", date());
    const auto second = collector.submitReview(2, 10, 3, "Okay", date());
    const auto third = collector.submitReview(1, 20, 4, "Good", date());

    EXPECT_EQ(first->reviewId(), 1);
    EXPECT_EQ(second->reviewId(), 2);
    EXPECT_EQ(third->reviewId(), 3);
    EXPECT_EQ(collector.totalReviews(), 3U);
    EXPECT_EQ(collector.reviews().size(), 3U);
    EXPECT_EQ(collector.findById(2), second);
    EXPECT_THROW(static_cast<void>(collector.findById(99)), InvalidReviewException);

    EXPECT_EQ(collector.reviewsForItem(10).size(), 2U);
    EXPECT_TRUE(collector.reviewsForItem(99).empty());
    EXPECT_EQ(collector.reviewsByMember(1).size(), 2U);
    EXPECT_TRUE(collector.reviewsByMember(99).empty());
    EXPECT_DOUBLE_EQ(collector.averageRatingFor(10), 4.0);
    EXPECT_DOUBLE_EQ(collector.averageRatingFor(20), 4.0);
    EXPECT_DOUBLE_EQ(collector.averageRatingFor(99), 0.0);

    const auto positive = collector.positiveReviewsFor(10);
    ASSERT_EQ(positive.size(), 1U);
    EXPECT_EQ(positive.front(), first);
    EXPECT_EQ(collector.positiveReviewsFor(20).size(), 1U);
    EXPECT_TRUE(collector.positiveReviewsFor(99).empty());
}

TEST(ReviewCollectorTest, FailedSubmissionDoesNotConsumeIdAndRemovesReviews) {
    ReviewCollector collector;

    EXPECT_THROW(static_cast<void>(collector.submitReview(1, 1, 0, "Bad", date())),
                 InvalidRatingException);
    const auto first = collector.submitReview(1, 1, 5, "Great", date());
    EXPECT_EQ(first->reviewId(), 1);
    EXPECT_THROW(static_cast<void>(collector.submitReview(1, 1, 4, "", date())),
                 InvalidReviewException);
    const auto second = collector.submitReview(1, 1, 4, "Good", date());
    EXPECT_EQ(second->reviewId(), 2);

    collector.removeReview(1);
    EXPECT_EQ(collector.totalReviews(), 1U);
    EXPECT_THROW(static_cast<void>(collector.findById(1)), InvalidReviewException);
    EXPECT_THROW(collector.removeReview(99), InvalidReviewException);
}

TEST(AcquisitionRequestTest, ExposesRequestDataAndTransitionsToReceived) {
    const auto request = acquisitionRequest(1, "New Book", "Author", "Publisher", 3, 100.0, 7,
                                            date(1, 11, 2026));

    EXPECT_EQ(request->requestId(), 1);
    EXPECT_EQ(request->title(), "New Book");
    EXPECT_EQ(request->authorName(), "Author");
    EXPECT_EQ(request->publisherName(), "Publisher");
    EXPECT_EQ(request->quantity(), 3);
    EXPECT_EQ(request->estimatedCost().amount(), 100.0);
    EXPECT_EQ(request->requestedBy(), 7);
    EXPECT_EQ(request->requestedOn().toString(), "01.11.2026");
    EXPECT_EQ(request->status(), AcquisitionStatus::Requested);
    EXPECT_FALSE(request->approvedOn().has_value());
    EXPECT_FALSE(request->receivedOn().has_value());
    EXPECT_TRUE(request->isOpen());
    EXPECT_EQ(request->totalCost().amount(), 300.0);
    EXPECT_EQ(request->summary(), "Request #1: New Book x3 (Requested) - 300.00 RUB");

    request->approve(date(2, 11, 2026));
    EXPECT_EQ(request->status(), AcquisitionStatus::Approved);
    ASSERT_TRUE(request->approvedOn().has_value());
    EXPECT_EQ(request->approvedOn()->toString(), "02.11.2026");
    EXPECT_TRUE(request->isOpen());

    request->markOrdered();
    EXPECT_EQ(request->status(), AcquisitionStatus::Ordered);
    request->receive(date(10, 11, 2026));
    EXPECT_EQ(request->status(), AcquisitionStatus::Received);
    ASSERT_TRUE(request->receivedOn().has_value());
    EXPECT_EQ(request->receivedOn()->toString(), "10.11.2026");
    EXPECT_FALSE(request->isOpen());
    EXPECT_EQ(request->summary(), "Request #1: New Book x3 (Received) - 300.00 RUB");

    EXPECT_THROW(request->approve(date(11, 11, 2026)), AcquisitionException);
    EXPECT_THROW(request->markOrdered(), AcquisitionException);
    EXPECT_THROW(request->receive(date(11, 11, 2026)), AcquisitionException);
    EXPECT_THROW(request->reject(), AcquisitionException);
}

TEST(AcquisitionRequestTest, RejectsInvalidTransitionsAndDates) {
    const auto requested = acquisitionRequest(2, "New Book", "Author", "Publisher", 1, 100.0, 7,
                                              date(10, 11, 2026));
    EXPECT_THROW(requested->approve(date(9, 11, 2026)), AcquisitionException);
    EXPECT_EQ(requested->status(), AcquisitionStatus::Requested);
    EXPECT_THROW(requested->markOrdered(), AcquisitionException);
    EXPECT_THROW(requested->receive(date(10, 11, 2026)), AcquisitionException);

    requested->approve(date(10, 11, 2026));
    EXPECT_THROW(requested->approve(date(11, 11, 2026)), AcquisitionException);
    requested->markOrdered();
    EXPECT_THROW(requested->markOrdered(), AcquisitionException);
    EXPECT_THROW(requested->receive(date(9, 11, 2026)), AcquisitionException);
    EXPECT_EQ(requested->status(), AcquisitionStatus::Ordered);
}

TEST(AcquisitionRequestTest, SupportsRejectionAndRejectsInvalidData) {
    const auto rejected = acquisitionRequest();
    rejected->reject();
    EXPECT_EQ(rejected->status(), AcquisitionStatus::Rejected);
    EXPECT_FALSE(rejected->isOpen());
    EXPECT_EQ(rejected->summary(), "Request #1: New Book x3 (Rejected) - 300.00 RUB");
    EXPECT_THROW(rejected->reject(), AcquisitionException);

    EXPECT_THROW(acquisitionRequest(0), AcquisitionException);
    EXPECT_THROW(acquisitionRequest(1, ""), AcquisitionException);
    EXPECT_THROW(acquisitionRequest(1, "New Book", ""), AcquisitionException);
    EXPECT_THROW(acquisitionRequest(1, "New Book", "Author", ""), AcquisitionException);
    EXPECT_THROW(acquisitionRequest(1, "New Book", "Author", "Publisher", 0), AcquisitionException);
    EXPECT_THROW(acquisitionRequest(1, "New Book", "Author", "Publisher", 101),
                 AcquisitionException);
    EXPECT_THROW(acquisitionRequest(1, "New Book", "Author", "Publisher", 1, 0.0),
                 AcquisitionException);
    EXPECT_THROW(acquisitionRequest(1, "New Book", "Author", "Publisher", 1, -1.0),
                 AcquisitionException);
    EXPECT_THROW(acquisitionRequest(1, "New Book", "Author", "Publisher", 1, 100.0, 0),
                 AcquisitionException);
}

TEST(AcquisitionsDeskTest, SubmitsFindsAndFiltersRequests) {
    AcquisitionsDesk desk;

    EXPECT_EQ(desk.totalRequests(), 0U);
    EXPECT_TRUE(desk.requests().empty());
    EXPECT_TRUE(desk.openRequests().empty());
    EXPECT_EQ(desk.totalEstimatedCost().amount(), 0.0);
    EXPECT_THROW(static_cast<void>(desk.findById(1)), AcquisitionException);

    EXPECT_THROW(static_cast<void>(desk.submitRequest("", "Author", "Publisher", 1, money(10.0), 7,
                                                      date(1, 11, 2026))),
                 AcquisitionException);
    const auto first = desk.submitRequest("Book A", "Author A", "Pub A", 2, money(100.0), 10,
                                          date(1, 11, 2026));
    const auto second = desk.submitRequest("Book B", "Author B", "Pub B", 1, money(50.0), 11,
                                           date(1, 11, 2026));
    const auto third = desk.submitRequest("Book C", "Author C", "Pub C", 5, money(10.0), 12,
                                          date(1, 11, 2026));

    EXPECT_EQ(first->requestId(), 1);
    EXPECT_EQ(second->requestId(), 2);
    EXPECT_EQ(third->requestId(), 3);
    EXPECT_EQ(desk.totalRequests(), 3U);
    EXPECT_EQ(desk.requests().size(), 3U);
    EXPECT_EQ(desk.findById(2), second);
    EXPECT_THROW(static_cast<void>(desk.findById(99)), AcquisitionException);
    EXPECT_EQ(desk.openRequests().size(), 3U);
    EXPECT_EQ(desk.requestsByStatus(AcquisitionStatus::Requested).size(), 3U);
    EXPECT_TRUE(desk.requestsByStatus(AcquisitionStatus::Received).empty());
    EXPECT_EQ(desk.totalEstimatedCost().amount(), 300.0);
}

TEST(AcquisitionsDeskTest, ApprovesOrdersReceivesAndRejectsRequests) {
    AcquisitionsDesk desk;
    const auto first = desk.submitRequest("Book A", "Author A", "Pub A", 2, money(100.0), 10,
                                          date(1, 11, 2026));
    const auto second = desk.submitRequest("Book B", "Author B", "Pub B", 1, money(50.0), 11,
                                           date(1, 11, 2026));
    const auto third = desk.submitRequest("Book C", "Author C", "Pub C", 5, money(10.0), 12,
                                          date(1, 11, 2026));

    EXPECT_EQ(desk.approve(1), first);
    EXPECT_EQ(first->status(), AcquisitionStatus::Approved);
    ASSERT_TRUE(first->approvedOn().has_value());
    EXPECT_EQ(first->approvedOn()->toString(), "01.11.2026");
    EXPECT_EQ(desk.approve(2, date(3, 11, 2026)), second);
    ASSERT_TRUE(second->approvedOn().has_value());
    EXPECT_EQ(second->approvedOn()->toString(), "03.11.2026");
    EXPECT_THROW(static_cast<void>(desk.approve(1)), AcquisitionException);
    EXPECT_THROW(static_cast<void>(desk.approve(99)), AcquisitionException);

    EXPECT_EQ(desk.reject(3), third);
    EXPECT_EQ(third->status(), AcquisitionStatus::Rejected);
    EXPECT_THROW(static_cast<void>(desk.reject(3)), AcquisitionException);

    EXPECT_EQ(desk.markOrdered(1), first);
    EXPECT_EQ(desk.markOrdered(2), second);
    EXPECT_EQ(first->status(), AcquisitionStatus::Ordered);
    EXPECT_EQ(desk.receive(2, date(5, 11, 2026)), second);
    EXPECT_EQ(second->status(), AcquisitionStatus::Received);
    EXPECT_TRUE(desk.requestsByStatus(AcquisitionStatus::Requested).empty());
    EXPECT_EQ(desk.requestsByStatus(AcquisitionStatus::Ordered).size(), 1U);
    EXPECT_EQ(desk.requestsByStatus(AcquisitionStatus::Received).size(), 1U);
    EXPECT_EQ(desk.requestsByStatus(AcquisitionStatus::Rejected).size(), 1U);
    EXPECT_EQ(desk.openRequests().size(), 1U);
    EXPECT_EQ(desk.openRequests().front(), first);
    EXPECT_EQ(desk.totalEstimatedCost().amount(), 250.0);
}

} // namespace

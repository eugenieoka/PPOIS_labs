#include "TestHelpers.h"

#include <gtest/gtest.h>

#include "library/Enums.h"
#include "library/exceptions/InvalidMemberDataException.h"
#include "library/exceptions/MemberNotFoundException.h"
#include "library/exceptions/ReservationException.h"
#include "library/members/AdultMember.h"
#include "library/members/ChildMember.h"
#include "library/members/LibraryCard.h"
#include "library/members/Member.h"
#include "library/members/MemberRegistry.h"
#include "library/members/Reservation.h"
#include "library/members/ReservationQueue.h"
#include "library/members/StudentMember.h"

namespace {

using namespace library;
using namespace library::test;

TEST(LibraryCardTest, ValidatesCardMetadata) {
    EXPECT_THROW(LibraryCard("", 1, date(1, 1, 2025), date(1, 1, 2030)),
                 InvalidMemberDataException);
    EXPECT_THROW(LibraryCard("CARD-1", 0, date(1, 1, 2025), date(1, 1, 2030)),
                 InvalidMemberDataException);
    EXPECT_THROW(LibraryCard("CARD-1", 1, date(1, 1, 2025), date(1, 1, 2025)),
                 InvalidMemberDataException);
    EXPECT_THROW(LibraryCard("CARD-1", 1, date(1, 1, 2025), date(1, 1, 2024)),
                 InvalidMemberDataException);
}

TEST(LibraryCardTest, ChecksValidityAndRenews) {
    LibraryCard card("CARD-1", 1, date(1, 1, 2025), date(1, 1, 2030));

    EXPECT_EQ(card.cardNumber(), "CARD-1");
    EXPECT_EQ(card.memberId(), 1);
    EXPECT_EQ(card.issuedOn().toString(), "01.01.2025");
    EXPECT_EQ(card.expiresOn().toString(), "01.01.2030");
    EXPECT_TRUE(card.active());
    EXPECT_TRUE(card.isValidOn(date(1, 1, 2025)));
    EXPECT_TRUE(card.isValidOn(date(1, 1, 2030)));
    EXPECT_FALSE(card.isValidOn(date(31, 12, 2024)));
    EXPECT_FALSE(card.isValidOn(date(2, 1, 2030)));
    EXPECT_FALSE(card.isExpiredOn(date(1, 1, 2030)));
    EXPECT_TRUE(card.isExpiredOn(date(2, 1, 2030)));

    card.renew(date(1, 1, 2035));
    EXPECT_EQ(card.expiresOn().toString(), "01.01.2035");
    EXPECT_THROW(card.renew(date(1, 1, 2035)), InvalidMemberDataException);
}

TEST(LibraryCardTest, DeactivatesAndReactivates) {
    LibraryCard card = libraryCard();

    card.deactivate();
    EXPECT_FALSE(card.active());
    EXPECT_FALSE(card.isValidOn(date(15, 11, 2026)));
    EXPECT_THROW(card.renew(date(1, 1, 2040)), InvalidMemberDataException);
    card.activate();
    EXPECT_TRUE(card.active());
    EXPECT_TRUE(card.isValidOn(date(15, 11, 2026)));
}

TEST(AdultMemberTest, ExposesProfileAndLimits) {
    const auto member = adultMember(1, "Engineer", "Acme");

    EXPECT_EQ(member->memberId(), 1);
    EXPECT_EQ(member->membershipClass(), "Adult");
    EXPECT_EQ(member->occupation(), "Engineer");
    EXPECT_EQ(member->employer(), "Acme");
    EXPECT_TRUE(member->isEmployed());
    EXPECT_EQ(member->borrowLimit(), 5);
    EXPECT_EQ(member->loanDays(), 14);
    EXPECT_EQ(member->discountFine(money(100.0)).amount(), 100.0);
    EXPECT_EQ(member->name().fullName(), "Anna Smirnova");
    EXPECT_EQ(member->card().cardNumber(), "CARD-1");
    EXPECT_EQ(member->registeredOn().toString(), "15.11.2026");
}

TEST(AdultMemberTest, SupportsUnemployedAndRejectsEmptyOccupation) {
    EXPECT_FALSE(adultMember(1, "Student", "")->isEmployed());
    EXPECT_THROW(AdultMember(1, libraryCard(), personName(), address(), contact(), date(), "",
                             "Acme"),
                 InvalidMemberDataException);
}

TEST(StudentMemberTest, AppliesStudentLimitsAndDiscount) {
    const auto member = studentMember(2, 0.25);

    EXPECT_EQ(member->membershipClass(), "Student");
    EXPECT_EQ(member->university(), "MSU");
    EXPECT_EQ(member->studentId(), "S-001");
    EXPECT_DOUBLE_EQ(member->discountRate(), 0.25);
    EXPECT_EQ(member->borrowLimit(), 7);
    EXPECT_EQ(member->loanDays(), 21);
    EXPECT_EQ(member->discountFine(money(100.0)).amount(), 75.0);
}

TEST(StudentMemberTest, RejectsInvalidStudentData) {
    EXPECT_THROW(StudentMember(2, libraryCard(2, "CARD-2"), personName(), address(), contact(),
                               date(), "", "S-001", 0.25),
                 InvalidMemberDataException);
    EXPECT_THROW(StudentMember(2, libraryCard(2, "CARD-2"), personName(), address(), contact(),
                               date(), "MSU", "", 0.25),
                 InvalidMemberDataException);
    EXPECT_THROW(StudentMember(2, libraryCard(2, "CARD-2"), personName(), address(), contact(),
                               date(), "MSU", "S-001", -0.1),
                 InvalidMemberDataException);
    EXPECT_THROW(StudentMember(2, libraryCard(2, "CARD-2"), personName(), address(), contact(),
                               date(), "MSU", "S-001", 1.1),
                 InvalidMemberDataException);
}

TEST(ChildMemberTest, ExposesGuardianAndLimits) {
    const auto member = childMember(3);

    EXPECT_EQ(member->membershipClass(), "Child");
    EXPECT_EQ(member->guardianName().fullName(), "Ivan Smirnov");
    EXPECT_EQ(member->guardianContact().phone(), "+7-900-000-00-03");
    EXPECT_TRUE(member->requiresGuardian());
    EXPECT_EQ(member->borrowLimit(), 3);
    EXPECT_EQ(member->loanDays(), 7);
    EXPECT_EQ(member->discountFine(money(100.0)).amount(), 100.0);
}

TEST(MemberTest, RejectsInvalidMemberIdentity) {
    EXPECT_THROW(AdultMember(0, LibraryCard("CARD-1", 1, date(1, 1, 2025),
                                            date(1, 1, 2030)),
                             personName(), address(), contact(), date(), "Engineer", ""),
                 InvalidMemberDataException);
    EXPECT_THROW(AdultMember(5, libraryCard(1, "CARD-1"), personName(), address(), contact(),
                             date(), "Engineer", ""),
                 InvalidMemberDataException);
}

TEST(MemberTest, HandlesStatusTransitions) {
    const auto member = adultMember();

    EXPECT_TRUE(member->isActive());
    EXPECT_TRUE(member->canBorrowOn(date(15, 11, 2026)));
    EXPECT_FALSE(member->canBorrowOn(date(1, 1, 2040)));

    member->suspend();
    EXPECT_EQ(member->status(), MemberStatus::Suspended);
    EXPECT_FALSE(member->isActive());
    EXPECT_FALSE(member->canBorrowOn(date(15, 11, 2026)));
    EXPECT_THROW(member->suspend(), InvalidMemberDataException);

    member->reinstate();
    EXPECT_TRUE(member->isActive());
    EXPECT_THROW(member->reinstate(), InvalidMemberDataException);

    member->close();
    EXPECT_EQ(member->status(), MemberStatus::Closed);
    EXPECT_THROW(member->close(), InvalidMemberDataException);
}

TEST(MemberTest, HandlesCardExpirationAndRenewal) {
    const LibraryCard card("CARD-9", 9, date(1, 1, 2020), date(1, 1, 2025));
    const auto member = std::make_shared<AdultMember>(9, card, personName(), address(),
                                                       contact(), date(1, 1, 2020), "Engineer",
                                                       "");
    EXPECT_FALSE(member->expireCardIfNeeded(date(1, 1, 2025)));
    EXPECT_TRUE(member->expireCardIfNeeded(date(2, 1, 2025)));
    EXPECT_EQ(member->status(), MemberStatus::Expired);
    EXPECT_FALSE(member->expireCardIfNeeded(date(3, 1, 2025)));

    member->renewCard(date(1, 1, 2030));
    EXPECT_EQ(member->status(), MemberStatus::Active);
    EXPECT_EQ(member->card().expiresOn().toString(), "01.01.2030");

    member->close();
    EXPECT_THROW(member->renewCard(date(1, 1, 2035)), InvalidMemberDataException);
}

TEST(MemberTest, UpdatesContactUnlessClosed) {
    const auto member = adultMember();
    member->updateContact(contact("new@example.com", "8-800-555-35-35"));
    EXPECT_EQ(member->contact().email(), "new@example.com");
    member->close();
    EXPECT_THROW(member->updateContact(contact()), InvalidMemberDataException);
}

TEST(MemberRegistryTest, RegistersAndFindsMembers) {
    MemberRegistry registry;
    auto first = adultMember(1, "Engineer", "Acme");
    auto second = studentMember(2, 0.25);

    registry.registerMember(first);
    registry.registerMember(second);
    EXPECT_EQ(registry.totalMembers(), 2U);
    EXPECT_EQ(registry.members().size(), 2U);
    EXPECT_EQ(registry.findById(1)->name().fullName(), "Anna Smirnova");
    EXPECT_EQ(registry.findByCardNumber("CARD-2")->memberId(), 2);
    EXPECT_THROW(registry.findById(99), MemberNotFoundException);
    EXPECT_THROW(registry.findByCardNumber("CARD-99"), MemberNotFoundException);
    EXPECT_THROW(registry.registerMember(nullptr), InvalidMemberDataException);
    EXPECT_THROW(registry.registerMember(adultMember(1, "Engineer", "Acme")),
                 InvalidMemberDataException);
    auto duplicateCard = std::make_shared<AdultMember>(
        5, libraryCard(5, "CARD-1"), personName(), address(), contact(), date(), "Engineer",
        "Acme");
    EXPECT_THROW(registry.registerMember(duplicateCard), InvalidMemberDataException);
}

TEST(MemberRegistryTest, ManagesStatusesAndQueries) {
    MemberRegistry registry;
    registry.registerMember(adultMember(1));
    registry.registerMember(studentMember(2));

    registry.suspendMember(1);
    EXPECT_EQ(registry.countByStatus(MemberStatus::Suspended), 1U);
    EXPECT_EQ(registry.activeMembers().size(), 1U);
    registry.reinstateMember(1);
    EXPECT_EQ(registry.activeMembers().size(), 2U);
    registry.closeMember(2);
    EXPECT_EQ(registry.countByStatus(MemberStatus::Closed), 1U);
    registry.renewCard(1, date(1, 1, 2040));
    EXPECT_EQ(registry.findById(1)->card().expiresOn().toString(), "01.01.2040");

    registry.clear();
    EXPECT_EQ(registry.totalMembers(), 0U);
    EXPECT_THROW(registry.suspendMember(99), MemberNotFoundException);
}

TEST(ReservationTest, ValidatesMetadataAndTransitions) {
    EXPECT_THROW(Reservation(0, 1, 1, date(), date()), ReservationException);
    EXPECT_THROW(Reservation(1, 0, 1, date(), date()), ReservationException);
    EXPECT_THROW(Reservation(1, 1, 0, date(), date()), ReservationException);
    EXPECT_THROW(Reservation(1, 1, 1, date(5, 11, 2026), date(1, 11, 2026)),
                 ReservationException);

    auto reservationValue = reservation();
    EXPECT_EQ(reservationValue->reservationId(), 1);
    EXPECT_EQ(reservationValue->memberId(), 1);
    EXPECT_EQ(reservationValue->itemId(), 1);
    EXPECT_EQ(reservationValue->createdAt().toString(), "01.11.2026");
    EXPECT_EQ(reservationValue->expiresOn().toString(), "05.11.2026");
    EXPECT_EQ(reservationValue->status(), ReservationStatus::Pending);
    EXPECT_TRUE(reservationValue->isActive());

    reservationValue->markReady();
    EXPECT_EQ(reservationValue->status(), ReservationStatus::Ready);
    EXPECT_THROW(reservationValue->markReady(), ReservationException);
    reservationValue->fulfill();
    EXPECT_EQ(reservationValue->status(), ReservationStatus::Fulfilled);
    EXPECT_FALSE(reservationValue->isActive());
    EXPECT_THROW(reservationValue->fulfill(), ReservationException);
    EXPECT_THROW(reservationValue->cancel(), ReservationException);
}

TEST(ReservationTest, CancelsAndExpires) {
    auto reservationValue = reservation();
    reservationValue->cancel();
    EXPECT_EQ(reservationValue->status(), ReservationStatus::Cancelled);
    EXPECT_FALSE(reservationValue->isActive());
    EXPECT_THROW(reservationValue->cancel(), ReservationException);

    auto expired = reservation(2);
    EXPECT_FALSE(expired->isExpiredOn(date(5, 11, 2026)));
    EXPECT_TRUE(expired->isExpiredOn(date(6, 11, 2026)));
    EXPECT_TRUE(expired->expireIfDue(date(6, 11, 2026)));
    EXPECT_EQ(expired->status(), ReservationStatus::Expired);
    EXPECT_FALSE(expired->expireIfDue(date(7, 11, 2026)));
    EXPECT_THROW(expired->fulfill(), ReservationException);
}

TEST(ReservationQueueTest, AddsCancelsAndFindsReservations) {
    ReservationQueue queue;
    auto first = reservation(1, 1, 1);
    auto second = reservation(2, 2, 1);

    queue.addReservation(first);
    queue.addReservation(second);
    EXPECT_EQ(queue.reservations().size(), 2U);
    EXPECT_EQ(queue.findById(2)->memberId(), 2);
    EXPECT_EQ(queue.activeCount(), 2U);
    EXPECT_TRUE(queue.hasActiveFor(1, 1));
    EXPECT_FALSE(queue.hasActiveFor(3, 1));
    EXPECT_THROW(queue.findById(99), ReservationException);
    EXPECT_THROW(queue.cancel(99), ReservationException);
    EXPECT_THROW(queue.addReservation(nullptr), ReservationException);
    EXPECT_THROW(queue.addReservation(reservation(1, 3, 2)), ReservationException);
    EXPECT_THROW(queue.addReservation(reservation(3, 1, 1)), ReservationException);

    queue.cancel(1);
    EXPECT_EQ(queue.activeCount(), 1U);
    EXPECT_FALSE(queue.hasActiveFor(1, 1));
}

TEST(ReservationQueueTest, MarksNextReadyAndExpiresDue) {
    ReservationQueue queue;
    auto first = reservation(1, 1, 1, date(1, 11, 2026), date(2, 11, 2026));
    auto second = reservation(2, 2, 1, date(1, 11, 2026), date(5, 11, 2026));
    queue.addReservation(first);
    queue.addReservation(second);

    EXPECT_EQ(queue.expireDue(date(3, 11, 2026)), 1);
    EXPECT_EQ(first->status(), ReservationStatus::Expired);
    EXPECT_EQ(queue.markNextReady(1, date(3, 11, 2026))->reservationId(), 2);
    EXPECT_EQ(second->status(), ReservationStatus::Ready);
    EXPECT_THROW(queue.markNextReady(1, date(3, 11, 2026)), ReservationException);
}

} // namespace

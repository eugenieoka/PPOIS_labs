#include "TestHelpers.h"

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <vector>

#include "library/Enums.h"
#include "library/analytics/CirculationStatistics.h"
#include "library/analytics/CollectionStatistics.h"
#include "library/analytics/EventLog.h"
#include "library/analytics/LibraryEvent.h"
#include "library/analytics/LibraryReport.h"
#include "library/catalog/LibraryCatalog.h"
#include "library/circulation/CirculationDesk.h"
#include "library/circulation/FineLedger.h"
#include "library/exceptions/InvalidEventException.h"
#include "library/exceptions/InvalidReportException.h"
#include "library/inventory/InventoryRegistry.h"
#include "library/members/MemberRegistry.h"

namespace {

using namespace library;
using namespace library::test;

TEST(LibraryEventTest, ExposesEventDataAndClassifiesTypes) {
    const LibraryEvent event(1, EventType::LoanCreated, 10, "Checked out copy",
                             date(1, 11, 2026));

    EXPECT_EQ(event.eventId(), 1);
    EXPECT_EQ(event.type(), EventType::LoanCreated);
    EXPECT_EQ(event.entityId(), 10);
    EXPECT_EQ(event.description(), "Checked out copy");
    EXPECT_EQ(event.occurredOn().toString(), "01.11.2026");
    EXPECT_TRUE(event.matchesType(EventType::LoanCreated));
    EXPECT_FALSE(event.matchesType(EventType::LoanReturned));
    EXPECT_TRUE(event.matchesEntity(10));
    EXPECT_FALSE(event.matchesEntity(11));
    EXPECT_TRUE(event.isLoanEvent());
    EXPECT_FALSE(event.isFinancialEvent());
    EXPECT_FALSE(event.isReservationEvent());
    EXPECT_FALSE(event.isCopyEvent());
    EXPECT_FALSE(event.isMemberEvent());
    EXPECT_EQ(event.summary(), "LoanCreated #10: Checked out copy @ 01.11.2026");

    EXPECT_TRUE(LibraryEvent(2, EventType::LoanReturned, 1, "Returned", date()).isLoanEvent());
    EXPECT_TRUE(LibraryEvent(3, EventType::LoanRenewed, 1, "Renewed", date()).isLoanEvent());
    EXPECT_TRUE(LibraryEvent(4, EventType::FineIssued, 1, "Fine", date()).isFinancialEvent());
    EXPECT_TRUE(LibraryEvent(5, EventType::FinePaid, 1, "Paid", date()).isFinancialEvent());
    EXPECT_TRUE(
        LibraryEvent(6, EventType::ReservationCreated, 1, "Reserved", date()).isReservationEvent());
    EXPECT_TRUE(LibraryEvent(7, EventType::ReservationFulfilled, 1, "Fulfilled", date())
                    .isReservationEvent());
    EXPECT_TRUE(LibraryEvent(8, EventType::CopyAdded, 1, "Added", date()).isCopyEvent());
    EXPECT_TRUE(
        LibraryEvent(9, EventType::CopySentToRepair, 1, "Repair", date()).isCopyEvent());
    EXPECT_TRUE(
        LibraryEvent(10, EventType::MemberRegistered, 1, "Registered", date()).isMemberEvent());
}

TEST(LibraryEventTest, RejectsInvalidEventData) {
    EXPECT_THROW(LibraryEvent(0, EventType::LoanCreated, 1, "Event", date()),
                 InvalidEventException);
    EXPECT_THROW(LibraryEvent(1, EventType::LoanCreated, 0, "Event", date()),
                 InvalidEventException);
    EXPECT_THROW(LibraryEvent(1, EventType::LoanCreated, 1, "", date()), InvalidEventException);
}

TEST(EventLogTest, RecordsFindsAndFiltersEvents) {
    EventLog log;

    EXPECT_EQ(log.totalEvents(), 0U);
    EXPECT_TRUE(log.events().empty());
    EXPECT_THROW(static_cast<void>(log.findById(1)), InvalidEventException);
    EXPECT_TRUE(log.eventsOfType(EventType::LoanCreated).empty());
    EXPECT_TRUE(log.eventsForEntity(10).empty());
    EXPECT_TRUE(log.recentEvents(2).empty());
    EXPECT_EQ(log.countOfType(EventType::LoanCreated), 0U);

    EXPECT_THROW(static_cast<void>(log.record(EventType::LoanCreated, 0, "Invalid", date())),
                 InvalidEventException);
    const auto first = log.record(EventType::LoanCreated, 10, "Loan created", date(1, 11, 2026));
    const auto second = log.record(EventType::LoanReturned, 10, "Loan returned", date(2, 11, 2026));
    const auto third = log.record(EventType::FineIssued, 20, "Fine issued", date(3, 11, 2026));
    const auto fourth = log.record(EventType::LoanCreated, 30, "Second loan", date(4, 11, 2026));

    EXPECT_EQ(first->eventId(), 1);
    EXPECT_EQ(second->eventId(), 2);
    EXPECT_EQ(third->eventId(), 3);
    EXPECT_EQ(fourth->eventId(), 4);
    EXPECT_EQ(log.totalEvents(), 4U);
    EXPECT_EQ(log.events().size(), 4U);
    EXPECT_EQ(log.findById(2), second);
    EXPECT_THROW(static_cast<void>(log.findById(99)), InvalidEventException);

    const auto loans = log.eventsOfType(EventType::LoanCreated);
    ASSERT_EQ(loans.size(), 2U);
    EXPECT_EQ(loans.front(), first);
    EXPECT_EQ(loans.back(), fourth);
    EXPECT_TRUE(log.eventsOfType(EventType::MemberRegistered).empty());
    EXPECT_EQ(log.eventsForEntity(10).size(), 2U);
    EXPECT_TRUE(log.eventsForEntity(99).empty());
    EXPECT_EQ(log.countOfType(EventType::LoanCreated), 2U);
    EXPECT_EQ(log.countOfType(EventType::FineIssued), 1U);
    EXPECT_EQ(log.countOfType(EventType::MemberRegistered), 0U);

    EXPECT_TRUE(log.recentEvents(0).empty());
    const auto recent = log.recentEvents(2);
    ASSERT_EQ(recent.size(), 2U);
    EXPECT_EQ(recent.front(), third);
    EXPECT_EQ(recent.back(), fourth);
    EXPECT_EQ(log.recentEvents(10).size(), 4U);
    EXPECT_EQ(log.recentEvents(4).size(), 4U);
}

TEST(EventLogTest, ClearsEventsWithoutResettingIds) {
    EventLog log;
    const auto first = log.record(EventType::CopyAdded, 1, "Added", date());
    EXPECT_EQ(first->eventId(), 1);

    log.clear();
    EXPECT_EQ(log.totalEvents(), 0U);
    EXPECT_THROW(static_cast<void>(log.findById(1)), InvalidEventException);
    const auto next = log.record(EventType::CopyAdded, 2, "Added again", date());
    EXPECT_EQ(next->eventId(), 2);
}

TEST(CirculationStatisticsTest, CapturesSnapshotFromDeskAndLedger) {
    InventoryRegistry inventory;
    auto copy1 = bookCopy(1, 1, "INV-1");
    auto copy2 = bookCopy(2, 1, "INV-2");
    auto copy3 = bookCopy(3, 1, "INV-3");
    inventory.registerCopy(copy1);
    inventory.registerCopy(copy2);
    inventory.registerCopy(copy3);
    auto member = adultMember(1);
    CirculationDesk desk(inventory);

    EXPECT_NE(desk.checkout(copy1, member, date(1, 11, 2026)), nullptr);
    EXPECT_NE(desk.checkout(copy2, member, date(1, 11, 2026)), nullptr);
    EXPECT_NE(desk.checkout(copy3, member, date(1, 11, 2026)), nullptr);
    EXPECT_EQ(desk.renewLoan(1, date(5, 11, 2026)).toString(), "22.11.2026");
    desk.acceptReturn(2, date(10, 11, 2026));

    FineLedger ledger;
    EXPECT_NE(ledger.issueFine(1, 3, money(100.0), date(18, 11, 2026)), nullptr);
    EXPECT_NE(ledger.issueFine(1, 1, money(50.0), date(18, 11, 2026)), nullptr);
    EXPECT_NE(ledger.payFine(1, money(100.0), PaymentMethod::Cash, date(18, 11, 2026)), nullptr);

    const auto stats = CirculationStatistics::snapshot(desk, ledger, date(18, 11, 2026));

    EXPECT_EQ(stats.totalLoans(), 3U);
    EXPECT_EQ(stats.activeLoans(), 2U);
    EXPECT_EQ(stats.returnedLoans(), 1U);
    EXPECT_EQ(stats.overdueLoans(), 1U);
    EXPECT_EQ(stats.totalRenewals(), 1U);
    EXPECT_EQ(stats.finesIssued(), 2U);
    EXPECT_EQ(stats.outstandingFines().amount(), 50.0);
    EXPECT_EQ(stats.collectedFines().amount(), 100.0);
    EXPECT_DOUBLE_EQ(stats.overdueRate(), 0.5);
    EXPECT_DOUBLE_EQ(stats.averageRenewalsPerLoan(), 1.0 / 3.0);
    EXPECT_DOUBLE_EQ(stats.fineCollectionRate(), 100.0 / 150.0);
    EXPECT_TRUE(stats.hasOverdueLoans());
    EXPECT_EQ(stats.summary(),
              "Loans: 3 total, 2 active, 1 returned, 1 overdue, 1 renewals; fines: 2 issued, "
              "100.00 RUB collected, 50.00 RUB outstanding");
}

TEST(CirculationStatisticsTest, HandlesEmptySnapshot) {
    InventoryRegistry inventory;
    CirculationDesk desk(inventory);
    FineLedger ledger;

    const auto stats = CirculationStatistics::snapshot(desk, ledger, date());

    EXPECT_EQ(stats.totalLoans(), 0U);
    EXPECT_EQ(stats.activeLoans(), 0U);
    EXPECT_EQ(stats.returnedLoans(), 0U);
    EXPECT_EQ(stats.overdueLoans(), 0U);
    EXPECT_EQ(stats.totalRenewals(), 0U);
    EXPECT_EQ(stats.finesIssued(), 0U);
    EXPECT_EQ(stats.outstandingFines().amount(), 0.0);
    EXPECT_EQ(stats.collectedFines().amount(), 0.0);
    EXPECT_DOUBLE_EQ(stats.overdueRate(), 0.0);
    EXPECT_DOUBLE_EQ(stats.averageRenewalsPerLoan(), 0.0);
    EXPECT_DOUBLE_EQ(stats.fineCollectionRate(), 1.0);
    EXPECT_FALSE(stats.hasOverdueLoans());
}

TEST(CirculationStatisticsTest, ValidatesCountsAndMoney) {
    EXPECT_NO_THROW(CirculationStatistics(2, 1, 1, 1, 3, 4, money(50.0), money(100.0)));
    EXPECT_THROW(CirculationStatistics(2, 3, 0, 0, 0, 0, money(0.0), money(0.0)),
                 InvalidReportException);
    EXPECT_THROW(CirculationStatistics(2, 0, 3, 0, 0, 0, money(0.0), money(0.0)),
                 InvalidReportException);
    EXPECT_THROW(CirculationStatistics(2, 2, 1, 0, 0, 0, money(0.0), money(0.0)),
                 InvalidReportException);
    EXPECT_THROW(CirculationStatistics(2, 1, 1, 2, 0, 0, money(0.0), money(0.0)),
                 InvalidReportException);
    EXPECT_THROW(CirculationStatistics(1, 1, 0, 0, 0, 0, Money(-1.0, "RUB"), money(0.0)),
                 InvalidReportException);
    EXPECT_THROW(CirculationStatistics(1, 1, 0, 0, 0, 0, money(0.0), Money(-1.0, "RUB")),
                 InvalidReportException);
    EXPECT_THROW(CirculationStatistics(1, 1, 0, 0, 0, 0, Money(50.0, "USD"), money(100.0)),
                 InvalidReportException);
}

TEST(CollectionStatisticsTest, CapturesSnapshotFromCatalogAndInventory) {
    LibraryCatalog catalog;
    catalog.addItem(book(1));
    catalog.addItem(periodical(2));
    InventoryRegistry inventory;
    auto available = bookCopy(1, 1, "INV-1");
    auto onLoan = bookCopy(2, 1, "INV-2");
    auto inRepair = bookCopy(3, 1, "INV-3");
    auto lost = bookCopy(4, 1, "INV-4");
    auto withdrawn = bookCopy(5, 1, "INV-5");
    onLoan->borrow();
    inRepair->sendToRepair();
    lost->markLost();
    withdrawn->withdraw();
    inventory.registerCopy(available);
    inventory.registerCopy(onLoan);
    inventory.registerCopy(inRepair);
    inventory.registerCopy(lost);
    inventory.registerCopy(withdrawn);

    const auto stats = CollectionStatistics::snapshot(catalog, inventory);

    EXPECT_EQ(stats.catalogItems(), 2U);
    EXPECT_EQ(stats.totalCopies(), 5U);
    EXPECT_EQ(stats.availableCopies(), 1U);
    EXPECT_EQ(stats.onLoanCopies(), 1U);
    EXPECT_EQ(stats.inRepairCopies(), 1U);
    EXPECT_EQ(stats.lostCopies(), 1U);
    EXPECT_EQ(stats.withdrawnCopies(), 1U);
    EXPECT_DOUBLE_EQ(stats.availableRate(), 0.2);
    EXPECT_EQ(stats.unavailableCopies(), 4U);
    EXPECT_TRUE(stats.hasAvailableCopies());
    EXPECT_EQ(stats.summary(),
              "Catalog: 2 items; copies: 5 total, 1 available, 1 on loan, 1 in repair, 1 lost, "
              "1 withdrawn");
}

TEST(CollectionStatisticsTest, HandlesEmptySnapshot) {
    LibraryCatalog catalog;
    InventoryRegistry inventory;

    const auto stats = CollectionStatistics::snapshot(catalog, inventory);

    EXPECT_EQ(stats.catalogItems(), 0U);
    EXPECT_EQ(stats.totalCopies(), 0U);
    EXPECT_EQ(stats.availableCopies(), 0U);
    EXPECT_DOUBLE_EQ(stats.availableRate(), 0.0);
    EXPECT_EQ(stats.unavailableCopies(), 0U);
    EXPECT_FALSE(stats.hasAvailableCopies());
    EXPECT_EQ(stats.summary(),
              "Catalog: 0 items; copies: 0 total, 0 available, 0 on loan, 0 in repair, 0 lost, "
              "0 withdrawn");
}

TEST(CollectionStatisticsTest, RejectsInconsistentCopyCounts) {
    EXPECT_NO_THROW(CollectionStatistics(1, 3, 1, 0, 0, 0, 0));
    EXPECT_THROW(CollectionStatistics(1, 2, 2, 1, 0, 0, 0), InvalidReportException);
    EXPECT_THROW(CollectionStatistics(0, 0, 1, 0, 0, 0, 0), InvalidReportException);
}

TEST(LibraryReportTest, GeneratesHealthyReportFromSubsystems) {
    LibraryCatalog catalog;
    catalog.addItem(book(1));
    catalog.addItem(periodical(2));
    InventoryRegistry inventory;
    for (int i = 1; i <= 3; ++i) {
        inventory.registerCopy(bookCopy(i, 1, "INV-" + std::to_string(i)));
    }
    auto copy4 = bookCopy(4, 1, "INV-4");
    inventory.registerCopy(copy4);
    auto member1 = adultMember(1);
    auto member2 = adultMember(2);
    MemberRegistry members;
    members.registerMember(member1);
    members.registerMember(member2);
    members.suspendMember(2);
    CirculationDesk desk(inventory);
    EXPECT_NE(desk.checkout(copy4, member1, date(10, 11, 2026)), nullptr);
    FineLedger ledger;

    const auto report = LibraryReport::generate("Monthly report", date(18, 11, 2026), catalog,
                                                inventory, desk, ledger, members);

    EXPECT_EQ(report.title(), "Monthly report");
    EXPECT_EQ(report.generatedOn().toString(), "18.11.2026");
    EXPECT_EQ(report.collection().catalogItems(), 2U);
    EXPECT_EQ(report.collection().totalCopies(), 4U);
    EXPECT_EQ(report.collection().availableCopies(), 3U);
    EXPECT_EQ(report.circulation().totalLoans(), 1U);
    EXPECT_EQ(report.circulation().activeLoans(), 1U);
    EXPECT_EQ(report.totalMembers(), 2U);
    EXPECT_EQ(report.activeMembers(), 1U);
    EXPECT_DOUBLE_EQ(report.memberActivityRate(), 0.5);
    EXPECT_DOUBLE_EQ(report.availabilityRate(), 0.75);
    EXPECT_DOUBLE_EQ(report.fineCollectionRate(), 1.0);
    EXPECT_TRUE(report.isHealthy());
    EXPECT_TRUE(report.warnings().empty());
    const auto text = report.summary();
    EXPECT_NE(text.find("Monthly report (18.11.2026)"), std::string::npos);
    EXPECT_NE(text.find("Catalog: 2 items; copies: 4 total, 3 available, 1 on loan"), std::string::npos);
    EXPECT_NE(text.find("Loans: 1 total, 1 active, 0 returned, 0 overdue, 0 renewals"),
              std::string::npos);
    EXPECT_NE(text.find("Members: 1/2 active"), std::string::npos);
    EXPECT_NE(text.find("Status: Healthy"), std::string::npos);
}

TEST(LibraryReportTest, DetectsUnhealthyReportAndWarnings) {
    const CollectionStatistics collection(1, 2, 1, 1, 0, 0, 0);
    const CirculationStatistics circulation(1, 0, 1, 0, 0, 1, money(50.0), money(50.0));
    const LibraryReport report("Alert report", date(), collection, circulation, 2, 1);

    EXPECT_FALSE(report.isHealthy());
    EXPECT_DOUBLE_EQ(report.memberActivityRate(), 0.5);
    EXPECT_DOUBLE_EQ(report.availabilityRate(), 0.5);
    EXPECT_DOUBLE_EQ(report.fineCollectionRate(), 0.5);
    const auto warnings = report.warnings();
    ASSERT_EQ(warnings.size(), 2U);
    EXPECT_EQ(warnings[0], "Low collection availability");
    EXPECT_EQ(warnings[1], "Low fine collection rate");
    EXPECT_NE(report.summary().find("Status: Attention required"), std::string::npos);
}

TEST(LibraryReportTest, ConsidersHealthyAtThresholds) {
    const CollectionStatistics collection(1, 10, 7, 3, 0, 0, 0);
    const CirculationStatistics circulation(1, 1, 0, 0, 0, 1, money(20.0), money(80.0));
    const LibraryReport report("Boundary report", date(), collection, circulation, 0, 0);

    EXPECT_TRUE(report.isHealthy());
    EXPECT_DOUBLE_EQ(report.availabilityRate(), 0.7);
    EXPECT_DOUBLE_EQ(report.fineCollectionRate(), 0.8);
    EXPECT_DOUBLE_EQ(report.memberActivityRate(), 0.0);
    EXPECT_TRUE(report.warnings().empty());
    EXPECT_NE(report.summary().find("Members: 0/0 active"), std::string::npos);
}

TEST(LibraryReportTest, RejectsInvalidReportData) {
    const CollectionStatistics collection(0, 0, 0, 0, 0, 0, 0);
    const CirculationStatistics circulation(0, 0, 0, 0, 0, 0, money(0.0), money(0.0));

    EXPECT_THROW(LibraryReport("", date(), collection, circulation, 0, 0),
                 InvalidReportException);
    EXPECT_THROW(LibraryReport("Report", date(), collection, circulation, 1, 2),
                 InvalidReportException);
}

} // namespace

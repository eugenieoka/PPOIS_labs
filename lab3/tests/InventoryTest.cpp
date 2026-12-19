#include "TestHelpers.h"

#include <gtest/gtest.h>

#include <memory>

#include "library/Enums.h"
#include "library/exceptions/InvalidCopyStateException.h"
#include "library/exceptions/InvalidInventoryDataException.h"
#include "library/exceptions/InventoryCapacityException.h"
#include "library/exceptions/ItemNotFoundException.h"
#include "library/inventory/BookCopy.h"
#include "library/inventory/Bookcase.h"
#include "library/inventory/DamageReport.h"
#include "library/inventory/InventoryRegistry.h"
#include "library/inventory/LibraryHall.h"
#include "library/inventory/RestorationJob.h"
#include "library/inventory/Shelf.h"

namespace {

using namespace library;
using namespace library::test;

TEST(BookCopyTest, ExposesMetadataAndStartsAvailable) {
    const auto copy = bookCopy(7, 1, "INV-7", CopyCondition::New, "S-9");

    EXPECT_EQ(copy->copyId(), 7);
    EXPECT_EQ(copy->item()->itemId(), 1);
    EXPECT_EQ(copy->inventoryNumber(), "INV-7");
    EXPECT_EQ(copy->condition(), CopyCondition::New);
    EXPECT_EQ(copy->status(), CopyStatus::Available);
    EXPECT_EQ(copy->shelfCode(), "S-9");
    EXPECT_EQ(copy->acquiredOn().toString(), "15.11.2026");
    EXPECT_TRUE(copy->isAvailable());
    EXPECT_STREQ(copy->conditionLabel(), "New");
}

TEST(BookCopyTest, MarksLostConditionAsLostStatus) {
    const auto copy = bookCopy(2, 1, "INV-2", CopyCondition::Lost);

    EXPECT_EQ(copy->status(), CopyStatus::Lost);
    EXPECT_FALSE(copy->isAvailable());
}

TEST(BookCopyTest, RejectsInvalidMetadata) {
    EXPECT_THROW(BookCopy(0, book(), "INV-1", CopyCondition::Good, "S-1", date()),
                 InvalidInventoryDataException);
    EXPECT_THROW(BookCopy(1, nullptr, "INV-1", CopyCondition::Good, "S-1", date()),
                 InvalidInventoryDataException);
    EXPECT_THROW(BookCopy(1, book(), "", CopyCondition::Good, "S-1", date()),
                 InvalidInventoryDataException);
    EXPECT_THROW(BookCopy(1, book(), "INV-1", CopyCondition::Good, "", date()),
                 InvalidInventoryDataException);
}

TEST(BookCopyTest, SupportsLoanAndReturnTransitions) {
    auto copy = bookCopy();

    copy->borrow();
    EXPECT_EQ(copy->status(), CopyStatus::OnLoan);
    EXPECT_FALSE(copy->isAvailable());
    EXPECT_THROW(copy->borrow(), InvalidCopyStateException);

    copy->returnCopy();
    EXPECT_EQ(copy->status(), CopyStatus::Available);
    EXPECT_THROW(copy->returnCopy(), InvalidCopyStateException);
}

TEST(BookCopyTest, SupportsRepairFlow) {
    auto copy = bookCopy();

    copy->sendToRepair();
    EXPECT_EQ(copy->status(), CopyStatus::InRepair);
    EXPECT_THROW(copy->sendToRepair(), InvalidCopyStateException);
    EXPECT_THROW(copy->completeRepair(CopyCondition::Lost), InvalidCopyStateException);

    copy->completeRepair(CopyCondition::Good);
    EXPECT_EQ(copy->status(), CopyStatus::Available);
    EXPECT_EQ(copy->condition(), CopyCondition::Good);
    EXPECT_THROW(copy->completeRepair(CopyCondition::Good), InvalidCopyStateException);
}

TEST(BookCopyTest, AllowsRepairFromLoan) {
    auto copy = bookCopy();
    copy->borrow();
    copy->sendToRepair();
    EXPECT_EQ(copy->status(), CopyStatus::InRepair);
}

TEST(BookCopyTest, SupportsLostAndWithdrawTransitions) {
    auto copy = bookCopy();

    copy->markLost();
    EXPECT_EQ(copy->status(), CopyStatus::Lost);
    EXPECT_EQ(copy->condition(), CopyCondition::Lost);
    EXPECT_THROW(copy->withdraw(), InvalidCopyStateException);

    auto withdrawn = bookCopy();
    withdrawn->withdraw();
    EXPECT_EQ(withdrawn->status(), CopyStatus::Withdrawn);
    EXPECT_THROW(withdrawn->markLost(), InvalidCopyStateException);
    EXPECT_THROW(withdrawn->withdraw(), InvalidCopyStateException);
}

TEST(BookCopyTest, RelocatesOnlyActiveCopies) {
    auto copy = bookCopy();
    copy->relocate("S-2");
    EXPECT_EQ(copy->shelfCode(), "S-2");
    EXPECT_THROW(copy->relocate(""), InvalidInventoryDataException);

    copy->markLost();
    EXPECT_THROW(copy->relocate("S-3"), InvalidCopyStateException);
}

TEST(ShelfTest, PlacesAndRemovesCopies) {
    auto shelfValue = shelf(1, "S-1", 2);

    EXPECT_EQ(shelfValue->shelfId(), 1);
    EXPECT_EQ(shelfValue->code(), "S-1");
    EXPECT_EQ(shelfValue->capacity(), 2);
    EXPECT_EQ(shelfValue->freeSlots(), 2);
    EXPECT_FALSE(shelfValue->isFull());
    EXPECT_FALSE(shelfValue->contains(10));

    shelfValue->placeCopy(10);
    shelfValue->placeCopy(11);
    EXPECT_TRUE(shelfValue->isFull());
    EXPECT_TRUE(shelfValue->contains(10));
    EXPECT_EQ(shelfValue->freeSlots(), 0);
    EXPECT_EQ(shelfValue->copyIds().size(), 2U);

    EXPECT_THROW(shelfValue->placeCopy(12), InventoryCapacityException);
    EXPECT_THROW(shelfValue->placeCopy(10), InvalidCopyStateException);
}

TEST(ShelfTest, RejectsDuplicateAndMissingCopies) {
    auto shelfValue = shelf(1, "S-1", 2);
    shelfValue->placeCopy(10);

    shelfValue->removeCopy(10);
    EXPECT_FALSE(shelfValue->contains(10));
    EXPECT_THROW(shelfValue->removeCopy(10), ItemNotFoundException);
}

TEST(ShelfTest, RejectsInvalidMetadata) {
    EXPECT_THROW(Shelf(0, "S-1", 2), InvalidInventoryDataException);
    EXPECT_THROW(Shelf(1, "", 2), InvalidInventoryDataException);
    EXPECT_THROW(Shelf(1, "S-1", 0), InventoryCapacityException);
}

TEST(BookcaseTest, ManagesShelvesAndCapacity) {
    auto caseValue = bookcase(1, "B-1");
    auto firstShelf = shelf(1, "S-1", 2);
    firstShelf->placeCopy(100);
    auto secondShelf = shelf(2, "S-2", 3);

    caseValue->addShelf(firstShelf);
    caseValue->addShelf(secondShelf);
    EXPECT_EQ(caseValue->bookcaseId(), 1);
    EXPECT_EQ(caseValue->name(), "B-1");
    EXPECT_EQ(caseValue->shelves().size(), 2U);
    EXPECT_EQ(caseValue->totalCapacity(), 5);
    EXPECT_EQ(caseValue->freeCapacity(), 4);
    EXPECT_EQ(caseValue->findShelfByCode("S-2")->shelfId(), 2);
    EXPECT_THROW(caseValue->findShelfByCode("S-9"), ItemNotFoundException);
    EXPECT_THROW(caseValue->addShelf(nullptr), InvalidInventoryDataException);
    EXPECT_THROW(caseValue->addShelf(shelf(1, "S-3", 1)), InvalidInventoryDataException);
}

TEST(BookcaseTest, RejectsInvalidMetadata) {
    EXPECT_THROW(Bookcase(0, "B-1"), InvalidInventoryDataException);
    EXPECT_THROW(Bookcase(1, ""), InvalidInventoryDataException);
}

TEST(LibraryHallTest, ManagesBookcasesAndCapacity) {
    auto hall = libraryHall(1, "Hall A");
    auto firstCase = bookcase(1, "B-1");
    firstCase->addShelf(shelf(1, "S-1", 2));
    auto secondCase = bookcase(2, "B-2");
    secondCase->addShelf(shelf(2, "S-2", 4));

    hall->addBookcase(firstCase);
    hall->addBookcase(secondCase);
    EXPECT_EQ(hall->hallId(), 1);
    EXPECT_EQ(hall->name(), "Hall A");
    EXPECT_EQ(hall->bookcases().size(), 2U);
    EXPECT_EQ(hall->totalCapacity(), 6);
    EXPECT_EQ(hall->freeCapacity(), 6);
    EXPECT_EQ(hall->findBookcase(2)->name(), "B-2");
    EXPECT_THROW(hall->findBookcase(9), ItemNotFoundException);
    EXPECT_THROW(hall->addBookcase(nullptr), InvalidInventoryDataException);
    EXPECT_THROW(hall->addBookcase(bookcase(1, "Dup")), InvalidInventoryDataException);
}

TEST(LibraryHallTest, RejectsInvalidMetadata) {
    EXPECT_THROW(LibraryHall(0, "Hall"), InvalidInventoryDataException);
    EXPECT_THROW(LibraryHall(1, ""), InvalidInventoryDataException);
}

TEST(InventoryRegistryTest, RegistersAndFindsCopies) {
    InventoryRegistry registry;
    auto first = bookCopy(1, 1, "INV-1", CopyCondition::Good, "S-1");
    auto second = bookCopy(2, 1, "INV-2", CopyCondition::Worn, "S-2");
    second->borrow();

    registry.registerCopy(first);
    registry.registerCopy(second);
    EXPECT_EQ(registry.totalCopies(), 2U);
    EXPECT_EQ(registry.copies().size(), 2U);
    EXPECT_EQ(registry.findCopy(1)->inventoryNumber(), "INV-1");
    EXPECT_EQ(registry.findCopyByInventoryNumber("INV-2")->copyId(), 2);
    EXPECT_THROW(registry.findCopy(99), ItemNotFoundException);
    EXPECT_THROW(registry.findCopyByInventoryNumber("INV-99"), ItemNotFoundException);
    EXPECT_THROW(registry.registerCopy(nullptr), InvalidInventoryDataException);
    EXPECT_THROW(registry.registerCopy(bookCopy(1, 1, "INV-9")), InvalidInventoryDataException);
    EXPECT_THROW(registry.registerCopy(bookCopy(3, 1, "INV-1")), InvalidInventoryDataException);
}

TEST(InventoryRegistryTest, FiltersCopiesByStateAndItem) {
    InventoryRegistry registry;
    auto first = bookCopy(1, 1, "INV-1", CopyCondition::New, "S-1");
    auto second = bookCopy(2, 1, "INV-2", CopyCondition::Worn, "S-2");
    auto third = bookCopy(3, 2, "INV-3", CopyCondition::New, "S-3");
    second->borrow();

    registry.registerCopy(first);
    registry.registerCopy(second);
    registry.registerCopy(third);
    EXPECT_EQ(registry.availableCopiesFor(1).size(), 1U);
    EXPECT_EQ(registry.availableCopiesFor(2).size(), 1U);
    EXPECT_EQ(registry.copiesByStatus(CopyStatus::OnLoan).size(), 1U);
    EXPECT_EQ(registry.copiesByCondition(CopyCondition::New).size(), 2U);
    EXPECT_EQ(registry.countByStatus(CopyStatus::Available), 2U);
}

TEST(InventoryRegistryTest, RelocatesAndMarksCopiesLost) {
    InventoryRegistry registry;
    registry.registerCopy(bookCopy(1, 1, "INV-1"));

    registry.relocateCopy(1, "S-5");
    EXPECT_EQ(registry.findCopy(1)->shelfCode(), "S-5");
    registry.markLost(1);
    EXPECT_EQ(registry.findCopy(1)->status(), CopyStatus::Lost);
    EXPECT_THROW(registry.markLost(99), ItemNotFoundException);

    registry.clear();
    EXPECT_EQ(registry.totalCopies(), 0U);
}

TEST(DamageReportTest, ResolvesReportAndBuildsSummary) {
    auto report = damageReport(1, 2);

    EXPECT_EQ(report->reportId(), 1);
    EXPECT_EQ(report->copyId(), 2);
    EXPECT_EQ(report->description(), "Torn page");
    EXPECT_EQ(report->reportedOn().toString(), "15.11.2026");
    EXPECT_EQ(report->repairCost().amount(), 100.0);
    EXPECT_FALSE(report->resolved());
    EXPECT_TRUE(report->isOpen());
    EXPECT_EQ(report->summary(), "Report #1: Torn page (100.00 RUB, open)");

    report->resolve();
    EXPECT_TRUE(report->resolved());
    EXPECT_FALSE(report->isOpen());
    EXPECT_EQ(report->summary(), "Report #1: Torn page (100.00 RUB, resolved)");
    EXPECT_THROW(report->resolve(), InvalidCopyStateException);
}

TEST(DamageReportTest, RejectsInvalidData) {
    EXPECT_THROW(DamageReport(0, 1, "Damage", date(), money()), InvalidInventoryDataException);
    EXPECT_THROW(DamageReport(1, 0, "Damage", date(), money()), InvalidInventoryDataException);
    EXPECT_THROW(DamageReport(1, 1, "", date(), money()), InvalidInventoryDataException);
    EXPECT_THROW(DamageReport(1, 1, "Damage", date(), Money(-1.0, "RUB")),
                 InvalidInventoryDataException);
}

TEST(RestorationJobTest, CompletesAndMeasuresDuration) {
    auto job = restorationJob(1, 2);
    EXPECT_EQ(job->jobId(), 1);
    EXPECT_EQ(job->copyId(), 2);
    EXPECT_EQ(job->restorerName(), "Ivan Restorer");
    EXPECT_EQ(job->startedOn().toString(), "01.11.2026");
    EXPECT_EQ(job->cost().amount(), 500.0);
    EXPECT_FALSE(job->completed());
    EXPECT_THROW(static_cast<void>(job->durationDays()), InvalidCopyStateException);
    EXPECT_EQ(job->summary(), "Restoration #1 for copy 2: in progress, 500.00 RUB");

    job->complete(date(10, 11, 2026));
    EXPECT_TRUE(job->completed());
    EXPECT_EQ(job->completedOn().toString(), "10.11.2026");
    EXPECT_EQ(job->durationDays(), 9);
    EXPECT_EQ(job->summary(), "Restoration #1 for copy 2: completed, 500.00 RUB");
    EXPECT_THROW(job->complete(date(11, 11, 2026)), InvalidCopyStateException);
}

TEST(RestorationJobTest, RejectsCompletionBeforeStart) {
    auto job = restorationJob();

    EXPECT_THROW(job->complete(date(31, 10, 2026)), InvalidCopyStateException);
}

TEST(RestorationJobTest, DetectsOverdueJobs) {
    const auto job = restorationJob();

    EXPECT_FALSE(job->isOverdue(date(10, 11, 2026), 10));
    EXPECT_FALSE(job->isOverdue(date(11, 11, 2026), 10));
    EXPECT_TRUE(job->isOverdue(date(12, 11, 2026), 10));
    EXPECT_THROW(static_cast<void>(job->isOverdue(date(), -1)), InvalidInventoryDataException);
}

TEST(RestorationJobTest, RejectsInvalidData) {
    EXPECT_THROW(RestorationJob(0, 1, "Restorer", date(), money()), InvalidInventoryDataException);
    EXPECT_THROW(RestorationJob(1, 0, "Restorer", date(), money()), InvalidInventoryDataException);
    EXPECT_THROW(RestorationJob(1, 1, "", date(), money()), InvalidInventoryDataException);
    EXPECT_THROW(RestorationJob(1, 1, "Restorer", date(), Money(-1.0, "RUB")),
                 InvalidInventoryDataException);
}

} // namespace

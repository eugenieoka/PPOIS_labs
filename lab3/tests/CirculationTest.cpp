#include "TestHelpers.h"

#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "library/Enums.h"
#include "library/circulation/CirculationDesk.h"
#include "library/circulation/FeePayment.h"
#include "library/circulation/Fine.h"
#include "library/circulation/FineLedger.h"
#include "library/circulation/FineSchedule.h"
#include "library/circulation/HomeLoan.h"
#include "library/circulation/InterlibraryLoan.h"
#include "library/circulation/Loan.h"
#include "library/circulation/ReadingRoomLoan.h"
#include "library/exceptions/FineException.h"
#include "library/exceptions/InsufficientPaymentException.h"
#include "library/exceptions/InvalidLoanStateException.h"
#include "library/exceptions/InvalidMemberDataException.h"
#include "library/exceptions/ItemNotAvailableException.h"
#include "library/exceptions/LoanLimitExceededException.h"
#include "library/exceptions/LoanNotFoundException.h"
#include "library/exceptions/MemberSuspendedException.h"

namespace {

using namespace library;
using namespace library::test;

TEST(FineScheduleTest, ExposesConfigurationAndGracePeriod) {
    const FineSchedule schedule = fineSchedule(10.0, 500.0, 1, 1.5);

    EXPECT_EQ(schedule.dailyRate().amount(), 10.0);
    EXPECT_EQ(schedule.maxFine().amount(), 500.0);
    EXPECT_EQ(schedule.graceDays(), 1);
    EXPECT_DOUBLE_EQ(schedule.lostItemMultiplier(), 1.5);
    EXPECT_TRUE(schedule.hasGracePeriod(0));
    EXPECT_TRUE(schedule.hasGracePeriod(1));
    EXPECT_FALSE(schedule.hasGracePeriod(2));
}

TEST(FineScheduleTest, CalculatesFinesAndLostItemCharge) {
    const FineSchedule schedule = fineSchedule(10.0, 500.0, 1, 1.5);

    EXPECT_EQ(schedule.fineFor(0).amount(), 0.0);
    EXPECT_EQ(schedule.fineFor(1).amount(), 0.0);
    EXPECT_EQ(schedule.fineFor(2).amount(), 10.0);
    EXPECT_EQ(schedule.fineFor(100).amount(), 500.0);
    EXPECT_EQ(schedule.lostItemCharge(money(200.0)).amount(), 300.0);
}

TEST(FineScheduleTest, RejectsInvalidConfiguration) {
    EXPECT_THROW(FineSchedule(Money(-1.0, "RUB"), money(500.0), 1, 1.5), FineException);
    EXPECT_THROW(FineSchedule(money(10.0), Money(-1.0, "RUB"), 1, 1.5), FineException);
    EXPECT_THROW(FineSchedule(Money(10.0, "USD"), money(500.0), 1, 1.5), FineException);
    EXPECT_THROW(FineSchedule(money(10.0), money(500.0), -1, 1.5), FineException);
    EXPECT_THROW(FineSchedule(money(10.0), money(500.0), 1, -0.1), FineException);
}

TEST(FineScheduleTest, RejectsNegativeDaysAndReplacementPrice) {
    const FineSchedule schedule = fineSchedule();

    EXPECT_THROW(static_cast<void>(schedule.fineFor(-1)), FineException);
    EXPECT_THROW(static_cast<void>(schedule.lostItemCharge(Money(-1.0, "RUB"))), FineException);
}

TEST(LoanTest, ValidatesCoreLoanData) {
    EXPECT_THROW(HomeLoan(0, 1, 1, date(1, 11, 2026), date(15, 11, 2026), 2),
                 InvalidLoanStateException);
    EXPECT_THROW(HomeLoan(1, 0, 1, date(1, 11, 2026), date(15, 11, 2026), 2),
                 InvalidLoanStateException);
    EXPECT_THROW(HomeLoan(1, 1, 0, date(1, 11, 2026), date(15, 11, 2026), 2),
                 InvalidLoanStateException);
    EXPECT_THROW(HomeLoan(1, 1, 1, date(15, 11, 2026), date(1, 11, 2026), 2),
                 InvalidLoanStateException);
    EXPECT_THROW(HomeLoan(1, 1, 1, date(1, 11, 2026), date(15, 11, 2026), -1),
                 InvalidLoanStateException);
}

TEST(LoanTest, ExposesLoanMetadataAndRenews) {
    const auto loan = homeLoan(1, date(1, 11, 2026), date(15, 11, 2026), 2);

    EXPECT_EQ(loan->loanId(), 1);
    EXPECT_EQ(loan->copyId(), 1);
    EXPECT_EQ(loan->memberId(), 1);
    EXPECT_EQ(loan->borrowedOn().toString(), "01.11.2026");
    EXPECT_EQ(loan->dueOn().toString(), "15.11.2026");
    EXPECT_FALSE(loan->returnedOn().has_value());
    EXPECT_EQ(loan->renewals(), 0);
    EXPECT_EQ(loan->status(), LoanStatus::Active);
    EXPECT_EQ(loan->loanType(), "HomeLoan");
    EXPECT_EQ(loan->maxRenewals(), 2);
    EXPECT_EQ(loan->renewalLimit(), 2);
    EXPECT_EQ(loan->renewalDays(), 7);
    EXPECT_TRUE(loan->isActive());
    EXPECT_TRUE(loan->canRenew());

    EXPECT_EQ(loan->renew(date(5, 11, 2026)).toString(), "22.11.2026");
    EXPECT_EQ(loan->renewals(), 1);
    EXPECT_EQ(loan->renew(date(6, 11, 2026)).toString(), "29.11.2026");
    EXPECT_FALSE(loan->canRenew());
    EXPECT_THROW(static_cast<void>(loan->renew(date(7, 11, 2026))), InvalidLoanStateException);
}

TEST(LoanTest, RejectsRenewalOfOverdueOrReturnedLoans) {
    const auto overdue = homeLoan(1, date(1, 11, 2026), date(2, 11, 2026), 2);
    EXPECT_THROW(static_cast<void>(overdue->renew(date(3, 11, 2026))),
                 InvalidLoanStateException);

    const auto returned = homeLoan(2);
    returned->markReturned(date(10, 11, 2026));
    EXPECT_FALSE(returned->canRenew());
    EXPECT_THROW(static_cast<void>(returned->renew(date(10, 11, 2026))),
                 InvalidLoanStateException);
}

TEST(LoanTest, DetectsOverdueLoansAndCalculatesFine) {
    const auto loan = homeLoan();
    const FineSchedule schedule = fineSchedule();

    EXPECT_FALSE(loan->isOverdueOn(date(15, 11, 2026)));
    EXPECT_EQ(loan->daysOverdueOn(date(15, 11, 2026)), 0);
    EXPECT_EQ(loan->calculateFine(schedule, date(15, 11, 2026)).amount(), 0.0);
    EXPECT_TRUE(loan->isOverdueOn(date(18, 11, 2026)));
    EXPECT_EQ(loan->daysOverdueOn(date(18, 11, 2026)), 3);
    EXPECT_EQ(loan->calculateFine(schedule, date(18, 11, 2026)).amount(), 20.0);
}

TEST(LoanTest, MarksLoanReturnedAndRejectsInvalidReturn) {
    const auto early = homeLoan(1, date(10, 11, 2026), date(20, 11, 2026));
    EXPECT_THROW(early->markReturned(date(1, 11, 2026)), InvalidLoanStateException);

    const auto loan = homeLoan(2);
    loan->markReturned(date(10, 11, 2026));
    EXPECT_EQ(loan->status(), LoanStatus::Returned);
    EXPECT_TRUE(loan->returnedOn().has_value());
    EXPECT_EQ(loan->returnedOn()->toString(), "10.11.2026");
    EXPECT_FALSE(loan->isActive());
    EXPECT_FALSE(loan->isOverdueOn(date(20, 11, 2026)));
    EXPECT_EQ(loan->daysOverdueOn(date(20, 11, 2026)), 0);
    EXPECT_THROW(loan->markReturned(date(11, 11, 2026)), InvalidLoanStateException);
}

TEST(LoanTest, SupportsReadingRoomLoanMetadata) {
    const auto loan = readingRoomLoan(2, "A-1");

    EXPECT_EQ(loan->roomNumber(), "A-1");
    EXPECT_TRUE(loan->isInHouse());
    EXPECT_EQ(loan->loanType(), "ReadingRoomLoan");
    EXPECT_EQ(loan->maxRenewals(), 0);
    EXPECT_EQ(loan->renewalDays(), 0);
    EXPECT_FALSE(loan->canRenew());
    EXPECT_THROW(ReadingRoomLoan(2, 1, 1, date(1, 11, 2026), date(2, 11, 2026), ""),
                 InvalidLoanStateException);
}

TEST(LoanTest, SupportsInterlibraryLoanMetadata) {
    const auto loan = interlibraryLoan(3, "National Library", 50.0);

    EXPECT_EQ(loan->partnerLibrary(), "National Library");
    EXPECT_EQ(loan->requestFee().amount(), 50.0);
    EXPECT_EQ(loan->arrivalDate().toString(), "01.11.2026");
    EXPECT_TRUE(loan->matchesPartner("national library"));
    EXPECT_FALSE(loan->matchesPartner("City Library"));
    EXPECT_EQ(loan->loanType(), "InterlibraryLoan");
    EXPECT_EQ(loan->maxRenewals(), 0);
    EXPECT_THROW(InterlibraryLoan(3, 1, 1, date(1, 11, 2026), date(1, 12, 2026), "", money(10.0),
                                  date(1, 11, 2026)),
                 InvalidLoanStateException);
    EXPECT_THROW(InterlibraryLoan(3, 1, 1, date(1, 11, 2026), date(1, 12, 2026), "Partner",
                                  Money(-10.0, "RUB"), date(1, 11, 2026)),
                 InvalidLoanStateException);
}

TEST(FineTest, HandlesOutstandingAndPaidStates) {
    Fine value(1, 2, 3, money(100.0), date());

    EXPECT_EQ(value.fineId(), 1);
    EXPECT_EQ(value.memberId(), 2);
    EXPECT_EQ(value.loanId(), 3);
    EXPECT_EQ(value.amount().amount(), 100.0);
    EXPECT_EQ(value.issuedOn().toString(), "15.11.2026");
    EXPECT_EQ(value.status(), FineStatus::Outstanding);
    EXPECT_TRUE(value.isOutstanding());
    EXPECT_EQ(value.summary(), "Fine #1: 100.00 RUB (Outstanding)");

    value.pay();
    EXPECT_EQ(value.status(), FineStatus::Paid);
    EXPECT_FALSE(value.isOutstanding());
    EXPECT_EQ(value.summary(), "Fine #1: 100.00 RUB (Paid)");
    EXPECT_THROW(value.pay(), FineException);
    EXPECT_THROW(value.waive(), FineException);
}

TEST(FineTest, SupportsWaivingAndRejectsInvalidData) {
    Fine value(2, 2, 3, money(100.0), date());
    value.waive();
    EXPECT_EQ(value.status(), FineStatus::Waived);
    EXPECT_EQ(value.summary(), "Fine #2: 100.00 RUB (Waived)");
    EXPECT_THROW(value.waive(), FineException);

    EXPECT_THROW(Fine(0, 1, 1, money(100.0), date()), FineException);
    EXPECT_THROW(Fine(1, 0, 1, money(100.0), date()), FineException);
    EXPECT_THROW(Fine(1, 1, 0, money(100.0), date()), FineException);
    EXPECT_THROW(Fine(1, 1, 1, Money(0.0, "RUB"), date()), FineException);
    EXPECT_THROW(Fine(1, 1, 1, Money(-1.0, "RUB"), date()), FineException);
}

TEST(FeePaymentTest, ProcessesRefundsAndSummarizesPayment) {
    auto payment = feePayment(1, 1, 100.0, PaymentMethod::Card);

    EXPECT_EQ(payment->paymentId(), 1);
    EXPECT_EQ(payment->fineId(), 1);
    EXPECT_EQ(payment->amount().amount(), 100.0);
    EXPECT_EQ(payment->method(), PaymentMethod::Card);
    EXPECT_EQ(payment->paidOn().toString(), "15.11.2026");
    EXPECT_EQ(payment->status(), PaymentStatus::Pending);
    EXPECT_FALSE(payment->isSuccessful());
    EXPECT_EQ(payment->summary(), "Payment #1: 100.00 RUB via Card (Pending)");

    EXPECT_THROW(payment->refund(), FineException);
    payment->process(money(100.0));
    EXPECT_EQ(payment->status(), PaymentStatus::Completed);
    EXPECT_TRUE(payment->isSuccessful());
    EXPECT_EQ(payment->summary(), "Payment #1: 100.00 RUB via Card (Completed)");
    EXPECT_THROW(payment->process(money(100.0)), FineException);

    payment->refund();
    EXPECT_EQ(payment->status(), PaymentStatus::Refunded);
    EXPECT_FALSE(payment->isSuccessful());
    EXPECT_EQ(payment->summary(), "Payment #1: 100.00 RUB via Card (Refunded)");
    EXPECT_THROW(payment->refund(), FineException);
}

TEST(FeePaymentTest, RejectsInsufficientPaymentAndInvalidData) {
    auto payment = feePayment(1, 1, 100.0);

    EXPECT_THROW(payment->process(money(120.0)), InsufficientPaymentException);
    EXPECT_THROW(payment->process(Money(100.0, "USD")), InsufficientPaymentException);

    EXPECT_THROW(FeePayment(0, 1, money(100.0), PaymentMethod::Cash, date()), FineException);
    EXPECT_THROW(FeePayment(1, 0, money(100.0), PaymentMethod::Cash, date()), FineException);
    EXPECT_THROW(FeePayment(1, 1, Money(0.0, "RUB"), PaymentMethod::Cash, date()), FineException);
    EXPECT_THROW(FeePayment(1, 1, Money(-1.0, "RUB"), PaymentMethod::Cash, date()), FineException);
}

TEST(FineLedgerTest, IssuesFinesAndCalculatesOutstandingAmounts) {
    FineLedger ledger;

    EXPECT_THROW(ledger.findFine(1), FineException);
    EXPECT_THROW(ledger.issueFine(1, 10, Money(0.0, "RUB"), date()), FineException);
    auto first = ledger.issueFine(1, 10, money(100.0), date());
    auto second = ledger.issueFine(1, 11, money(50.0), date());
    auto third = ledger.issueFine(2, 12, money(30.0), date());

    EXPECT_EQ(first->fineId(), 1);
    EXPECT_EQ(second->fineId(), 2);
    EXPECT_EQ(third->fineId(), 3);
    EXPECT_EQ(ledger.fines().size(), 3U);
    EXPECT_EQ(ledger.findFine(2)->fineId(), 2);
    EXPECT_EQ(ledger.outstandingForMember(1).amount(), 150.0);
    EXPECT_EQ(ledger.outstandingForMember(3).amount(), 0.0);
    EXPECT_EQ(ledger.outstandingFines().size(), 3U);
    EXPECT_EQ(ledger.totalCollected().amount(), 0.0);
}

TEST(FineLedgerTest, PaysWaivesAndRefundsFines) {
    FineLedger ledger;
    auto first = ledger.issueFine(1, 10, money(100.0), date());
    auto second = ledger.issueFine(1, 11, money(50.0), date());

    EXPECT_THROW(ledger.payFine(99, money(100.0), PaymentMethod::Cash, date()), FineException);
    EXPECT_THROW(ledger.payFine(1, money(50.0), PaymentMethod::Cash, date()),
                 InsufficientPaymentException);
    EXPECT_EQ(first->status(), FineStatus::Outstanding);

    auto payment = ledger.payFine(1, money(100.0), PaymentMethod::Cash, date());
    EXPECT_EQ(payment->paymentId(), 1);
    EXPECT_EQ(payment->status(), PaymentStatus::Completed);
    EXPECT_EQ(first->status(), FineStatus::Paid);
    EXPECT_EQ(ledger.totalCollected().amount(), 100.0);
    EXPECT_EQ(ledger.payments().size(), 1U);
    EXPECT_THROW(ledger.payFine(1, money(100.0), PaymentMethod::Cash, date()), FineException);

    ledger.waiveFine(2);
    EXPECT_EQ(second->status(), FineStatus::Waived);
    EXPECT_THROW(ledger.waiveFine(2), FineException);
    EXPECT_EQ(ledger.outstandingForMember(1).amount(), 0.0);
    EXPECT_TRUE(ledger.outstandingFines().empty());

    ledger.payments().front()->refund();
    EXPECT_EQ(ledger.totalCollected().amount(), 0.0);
}

TEST(CirculationDeskTest, ChecksOutRenewsAndAcceptsReturn) {
    InventoryRegistry inventory;
    auto copy = bookCopy(1, 1, "INV-1");
    inventory.registerCopy(copy);
    auto member = adultMember(1);
    CirculationDesk desk(inventory);

    const auto loan = desk.checkout(copy, member, date(1, 11, 2026));
    EXPECT_EQ(loan->loanId(), 1);
    EXPECT_EQ(loan->copyId(), 1);
    EXPECT_EQ(loan->memberId(), 1);
    EXPECT_EQ(loan->loanType(), "HomeLoan");
    EXPECT_EQ(loan->borrowedOn().toString(), "01.11.2026");
    EXPECT_EQ(loan->dueOn().toString(), "15.11.2026");
    EXPECT_EQ(copy->status(), CopyStatus::OnLoan);
    EXPECT_EQ(desk.totalLoans(), 1U);
    EXPECT_EQ(desk.loans().size(), 1U);
    EXPECT_EQ(desk.findLoan(1)->loanId(), 1);
    EXPECT_EQ(desk.activeLoans().size(), 1U);
    EXPECT_EQ(desk.activeLoansForMember(1).size(), 1U);
    EXPECT_TRUE(desk.activeLoansForMember(2).empty());
    EXPECT_TRUE(desk.overdueLoans(date(15, 11, 2026)).empty());
    EXPECT_EQ(desk.overdueLoans(date(16, 11, 2026)).size(), 1U);
    EXPECT_EQ(desk.loansForCopy(1).size(), 1U);
    EXPECT_TRUE(desk.loansForCopy(9).empty());
    EXPECT_THROW(desk.findLoan(99), LoanNotFoundException);

    EXPECT_EQ(desk.renewLoan(1, date(5, 11, 2026)).toString(), "22.11.2026");
    EXPECT_EQ(loan->renewals(), 1);
    EXPECT_EQ(desk.renewLoan(1, date(6, 11, 2026)).toString(), "29.11.2026");
    EXPECT_THROW(static_cast<void>(desk.renewLoan(1, date(7, 11, 2026))),
                 InvalidLoanStateException);

    desk.acceptReturn(1, date(10, 11, 2026));
    EXPECT_EQ(copy->status(), CopyStatus::Available);
    EXPECT_EQ(desk.findLoan(1)->status(), LoanStatus::Returned);
    EXPECT_TRUE(desk.activeLoans().empty());
    EXPECT_THROW(desk.acceptReturn(1, date(10, 11, 2026)), InvalidLoanStateException);
}

TEST(CirculationDeskTest, SupportsReadingRoomLoans) {
    InventoryRegistry inventory;
    auto copy = bookCopy(1, 1, "INV-1");
    inventory.registerCopy(copy);
    CirculationDesk desk(inventory);

    const auto loan = desk.startReadingRoomLoan(copy, adultMember(1), date(1, 11, 2026), "A-1");
    const auto roomLoan = std::dynamic_pointer_cast<ReadingRoomLoan>(loan);
    ASSERT_NE(roomLoan, nullptr);
    EXPECT_EQ(roomLoan->roomNumber(), "A-1");
    EXPECT_EQ(loan->dueOn().toString(), "02.11.2026");
    EXPECT_EQ(copy->status(), CopyStatus::OnLoan);
    EXPECT_THROW(static_cast<void>(desk.renewLoan(loan->loanId(), date(1, 11, 2026))),
                 InvalidLoanStateException);
}

TEST(CirculationDeskTest, RejectsIneligibleBorrowersAndCopies) {
    InventoryRegistry inventory;
    auto copy = bookCopy(1, 1, "INV-1");
    inventory.registerCopy(copy);
    CirculationDesk desk(inventory);

    EXPECT_THROW(static_cast<void>(desk.checkout(nullptr, adultMember(1), date(1, 11, 2026))),
                 InvalidLoanStateException);
    EXPECT_THROW(static_cast<void>(desk.checkout(copy, nullptr, date(1, 11, 2026))),
                 InvalidLoanStateException);
    EXPECT_THROW(static_cast<void>(desk.startReadingRoomLoan(nullptr, adultMember(1),
                                                             date(1, 11, 2026), "A-1")),
                 InvalidLoanStateException);
    EXPECT_THROW(static_cast<void>(desk.startReadingRoomLoan(copy, nullptr, date(1, 11, 2026),
                                                             "A-1")),
                 InvalidLoanStateException);

    auto suspended = adultMember(2);
    suspended->suspend();
    EXPECT_THROW(static_cast<void>(desk.checkout(copy, suspended, date(1, 11, 2026))),
                 MemberSuspendedException);
    EXPECT_THROW(static_cast<void>(desk.checkout(copy, adultMember(3), date(1, 1, 2040))),
                 InvalidMemberDataException);

    auto busyCopy = bookCopy(2, 1, "INV-2");
    inventory.registerCopy(busyCopy);
    busyCopy->borrow();
    EXPECT_THROW(static_cast<void>(desk.checkout(busyCopy, adultMember(1), date(1, 11, 2026))),
                 ItemNotAvailableException);
}

TEST(CirculationDeskTest, EnforcesMemberLoanLimit) {
    InventoryRegistry inventory;
    CirculationDesk desk(inventory);
    auto member = adultMember(4);

    for (int i = 1; i <= 5; ++i) {
        auto copy = bookCopy(i, 1, "INV-" + std::to_string(i));
        inventory.registerCopy(copy);
        EXPECT_NE(desk.checkout(copy, member, date(1, 11, 2026)), nullptr);
    }
    auto sixth = bookCopy(6, 1, "INV-6");
    inventory.registerCopy(sixth);
    EXPECT_THROW(static_cast<void>(desk.checkout(sixth, member, date(1, 11, 2026))),
                 LoanLimitExceededException);
    EXPECT_EQ(sixth->status(), CopyStatus::Available);
}

} // namespace

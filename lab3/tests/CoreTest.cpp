#include "TestHelpers.h"

#include <gtest/gtest.h>

#include <initializer_list>
#include <cmath>
#include <limits>
#include <string>
#include <utility>
#include <vector>

#include "library/Enums.h"
#include "library/exceptions/InvalidAddressException.h"
#include "library/exceptions/InvalidContactException.h"
#include "library/exceptions/InvalidDateException.h"
#include "library/exceptions/InvalidIsbnException.h"
#include "library/exceptions/InvalidMoneyException.h"
#include "library/exceptions/InvalidPersonNameException.h"

namespace {

using namespace library;
using namespace library::test;

template <typename Enum>
void expectAllNames(std::initializer_list<std::pair<Enum, const char*>> values) {
    for (const auto& entry : values) {
        EXPECT_STREQ(toString(entry.first), entry.second);
    }
    EXPECT_STREQ(toString(static_cast<Enum>(255)), "Unknown");
}

TEST(AddressTest, FormatsAndComparesCities) {
    const Address first = address("Main", "Moscow", "101000", "1");
    const Address second = address("Second", "Moscow", "101001", "2");
    const Address third = address("Main", "Kazan", "420000", "1");

    EXPECT_EQ(first.format(), "Moscow, Main, 1, 101000");
    EXPECT_EQ(first.street(), "Main");
    EXPECT_EQ(first.city(), "Moscow");
    EXPECT_EQ(first.postalCode(), "101000");
    EXPECT_EQ(first.building(), "1");
    EXPECT_TRUE(first.sameCity(second));
    EXPECT_FALSE(first.sameCity(third));
}

TEST(AddressTest, RejectsEmptyFields) {
    EXPECT_THROW(address("", "Moscow", "101000", "1"), InvalidAddressException);
    EXPECT_THROW(address("Main", "", "101000", "1"), InvalidAddressException);
    EXPECT_THROW(address("Main", "Moscow", "", "1"), InvalidAddressException);
    EXPECT_THROW(address("Main", "Moscow", "101000", ""), InvalidAddressException);
}

TEST(PersonNameTest, FormatsNames) {
    const PersonName name = personName("Anna", "Smirnova");

    EXPECT_EQ(name.firstName(), "Anna");
    EXPECT_EQ(name.lastName(), "Smirnova");
    EXPECT_EQ(name.fullName(), "Anna Smirnova");
    EXPECT_EQ(name.initials(), "A. S.");
    EXPECT_EQ(name.shortName(), "Smirnova A.");
    EXPECT_TRUE(name.sameAs(personName("Anna", "Smirnova")));
    EXPECT_FALSE(name.sameAs(personName("Anna", "Ivanova")));
}

TEST(PersonNameTest, RejectsEmptyParts) {
    EXPECT_THROW(personName("", "Smirnova"), InvalidPersonNameException);
    EXPECT_THROW(personName("   ", "Smirnova"), InvalidPersonNameException);
    EXPECT_THROW(personName("Anna", ""), InvalidPersonNameException);
    EXPECT_THROW(personName("Anna", "\t"), InvalidPersonNameException);
}

TEST(ContactInfoTest, ValidatesAndMasksContacts) {
    const ContactInfo info = contact("anna@example.com", "+7-900-000-00-02");

    EXPECT_EQ(info.email(), "anna@example.com");
    EXPECT_EQ(info.phone(), "+7-900-000-00-02");
    EXPECT_EQ(info.maskedEmail(), "a***@example.com");
    EXPECT_TRUE(info.equals(contact("anna@example.com", "+7-900-000-00-02")));
    EXPECT_FALSE(info.equals(contact("other@example.com", "+7-900-000-00-02")));
}

TEST(ContactInfoTest, UpdatesValidContacts) {
    ContactInfo info = contact();

    info.updateEmail("new@library.org");
    info.updatePhone("8 (900) 123-45-67");

    EXPECT_EQ(info.email(), "new@library.org");
    EXPECT_EQ(info.phone(), "8 (900) 123-45-67");
}

TEST(ContactInfoTest, RejectsInvalidEmails) {
    const std::string tooLong(260, 'a');
    const std::vector<std::string> invalidEmails = {
        "", "plain", "@example.com", "user@", "user@example", "user@@example.com",
        "user@example.com ", tooLong + "@example.com"};

    for (const std::string& email : invalidEmails) {
        EXPECT_THROW(contact(email, "+7-900-000-00-02"), InvalidContactException) << email;
    }
    ContactInfo info = contact();
    EXPECT_THROW(info.updateEmail("broken"), InvalidContactException);
    EXPECT_EQ(info.email(), "anna@example.com");
}

TEST(ContactInfoTest, RejectsInvalidPhones) {
    const std::vector<std::string> invalidPhones = {
        "", "12345", "1234567890a", "+1234567890123456"};

    for (const std::string& phone : invalidPhones) {
        EXPECT_THROW(contact("anna@example.com", phone), InvalidContactException) << phone;
    }
    ContactInfo info = contact();
    EXPECT_THROW(info.updatePhone("bad"), InvalidContactException);
    EXPECT_EQ(info.phone(), "+7-900-000-00-02");
}

TEST(MoneyTest, ConstructsAndFormats) {
    const Money money(123.456, "RUB");

    EXPECT_NEAR(money.amount(), 123.46, 1e-9);
    EXPECT_EQ(money.currency(), "RUB");
    EXPECT_EQ(money.format(), "123.46 RUB");
    EXPECT_TRUE(money == Money(123.46, "RUB"));
    EXPECT_FALSE(money == Money(123.46, "USD"));
}

TEST(MoneyTest, UsesDefaultCurrency) {
    const Money money(10.0);
    EXPECT_EQ(money.currency(), "RUB");
    EXPECT_EQ(money.format(), "10.00 RUB");
}

TEST(MoneyTest, RejectsInvalidAmountsAndCurrencies) {
    EXPECT_THROW(Money(std::numeric_limits<double>::quiet_NaN(), "RUB"), InvalidMoneyException);
    EXPECT_THROW(Money(1.0, "RU"), InvalidMoneyException);
    EXPECT_THROW(Money(1.0, "RUBLES"), InvalidMoneyException);
}

TEST(MoneyTest, PerformsArithmeticAndPredicates) {
    const Money first(100.0, "RUB");
    const Money second(40.0, "RUB");

    EXPECT_EQ(first.add(second).amount(), 140.0);
    EXPECT_EQ(first.subtract(second).amount(), 60.0);
    EXPECT_EQ(first.multiply(1.5).amount(), 150.0);
    EXPECT_FALSE(first.isNegative());
    EXPECT_FALSE(first.isZero());
    EXPECT_TRUE(Money(0.0, "RUB").isZero());
    EXPECT_TRUE(first.subtract(Money(200.0, "RUB")).isNegative());
}

TEST(MoneyTest, RejectsCurrencyMismatchAndBadMultiplier) {
    const Money rub(100.0, "RUB");
    const Money usd(100.0, "USD");

    EXPECT_THROW(rub.add(usd), InvalidMoneyException);
    EXPECT_THROW(rub.subtract(usd), InvalidMoneyException);
    EXPECT_THROW(rub.multiply(std::numeric_limits<double>::infinity()), InvalidMoneyException);
}

TEST(IsbnTest, AcceptsValidIsbn13AndIsbn10) {
    const ISBN thirteen = isbn13();
    const ISBN ten = isbn10();
    const ISBN withX("080442957X");

    EXPECT_TRUE(thirteen.isIsbn13());
    EXPECT_FALSE(ten.isIsbn13());
    EXPECT_EQ(thirteen.value(), "9780306406157");
    EXPECT_EQ(thirteen.format(), "978-0-306-40615-7");
    EXPECT_EQ(ten.value(), "0306406152");
    EXPECT_EQ(ten.format(), "0-306-40615-2");
    EXPECT_EQ(withX.format(), "0-804-42957-X");
    EXPECT_TRUE(thirteen == ISBN("978-0-306-40615-7"));
    EXPECT_FALSE(thirteen == ten);
}

TEST(IsbnTest, NormalizesHyphensAndSpaces) {
    const ISBN value(" 978-0-306-40615-7 ");
    EXPECT_EQ(value.value(), "9780306406157");
    EXPECT_EQ(value.format(), "978-0-306-40615-7");
}

TEST(IsbnTest, RejectsInvalidValues) {
    EXPECT_THROW(ISBN("123"), InvalidIsbnException);
    EXPECT_THROW(ISBN("9780306406158"), InvalidIsbnException);
    EXPECT_THROW(ISBN("0306406153"), InvalidIsbnException);
    EXPECT_THROW(ISBN("978030640615A"), InvalidIsbnException);
    EXPECT_THROW(ISBN("abcdefghij"), InvalidIsbnException);

    EXPECT_FALSE(ISBN::isValid("123"));
    EXPECT_FALSE(ISBN::isValid("9780306406158"));
    EXPECT_FALSE(ISBN::isValid("0306406153"));
    EXPECT_FALSE(ISBN::isValid("030640615X"));
    EXPECT_TRUE(ISBN::isValid("9780306406157"));
    EXPECT_TRUE(ISBN::isValid("0-804-42957-X"));
}

TEST(LibraryDateTest, DefaultsToValidDate) {
    const LibraryDate value;
    EXPECT_EQ(value.day(), 1);
    EXPECT_EQ(value.month(), 1);
    EXPECT_EQ(value.year(), 2000);
    EXPECT_EQ(value.toString(), "01.01.2000");
}

TEST(LibraryDateTest, ValidatesCalendarDates) {
    EXPECT_TRUE(LibraryDate::isValidDate(29, 2, 2024));
    EXPECT_FALSE(LibraryDate::isValidDate(29, 2, 2023));
    EXPECT_FALSE(LibraryDate::isValidDate(31, 4, 2026));
    EXPECT_FALSE(LibraryDate::isValidDate(0, 1, 2026));
    EXPECT_FALSE(LibraryDate::isValidDate(1, 13, 2026));
    EXPECT_FALSE(LibraryDate::isValidDate(1, 1, 999));
    EXPECT_FALSE(LibraryDate::isValidDate(1, 1, 10000));
    EXPECT_TRUE(LibraryDate::isValidDate(29, 2, 2000));
    EXPECT_FALSE(LibraryDate::isValidDate(29, 2, 1900));

    EXPECT_THROW(LibraryDate(29, 2, 2023), InvalidDateException);
    EXPECT_THROW(LibraryDate(31, 4, 2026), InvalidDateException);
    EXPECT_THROW(LibraryDate(0, 1, 2026), InvalidDateException);
    EXPECT_THROW(LibraryDate(1, 13, 2026), InvalidDateException);
    EXPECT_THROW(LibraryDate(1, 1, 0), InvalidDateException);
}

TEST(LibraryDateTest, ComparesDates) {
    const LibraryDate first(31, 12, 2025);
    const LibraryDate second(1, 1, 2026);

    EXPECT_TRUE(first.isBefore(second));
    EXPECT_FALSE(first.isAfter(second));
    EXPECT_TRUE(second.isAfter(first));
    EXPECT_TRUE(first.sameDay(LibraryDate(31, 12, 2025)));
    EXPECT_FALSE(first.sameDay(second));
}

TEST(LibraryDateTest, AddsDaysAcrossMonthYearAndLeapBoundaries) {
    EXPECT_EQ(LibraryDate(31, 12, 2025).addDays(1).toString(), "01.01.2026");
    EXPECT_EQ(LibraryDate(28, 2, 2024).addDays(1).toString(), "29.02.2024");
    EXPECT_EQ(LibraryDate(29, 2, 2024).addDays(1).toString(), "01.03.2024");
    EXPECT_EQ(LibraryDate(1, 3, 2023).addDays(-1).toString(), "28.02.2023");
    EXPECT_EQ(LibraryDate(15, 11, 2026).addDays(0).toString(), "15.11.2026");
}

TEST(LibraryDateTest, RejectsOutOfRangeShift) {
    EXPECT_THROW(static_cast<void>(LibraryDate(1, 1, 1000).addDays(-1)), InvalidDateException);
    EXPECT_THROW(static_cast<void>(LibraryDate(31, 12, 9999).addDays(1)), InvalidDateException);
}

TEST(LibraryDateTest, ComputesDayDifference) {
    const LibraryDate first(31, 12, 2025);
    const LibraryDate second(1, 1, 2026);

    EXPECT_EQ(first.daysUntil(second), 1);
    EXPECT_EQ(second.daysUntil(first), -1);
    EXPECT_EQ(first.daysUntil(first), 0);
}

TEST(EnumTest, ConvertsCopyCondition) {
    expectAllNames<CopyCondition>({
        {CopyCondition::New, "New"},
        {CopyCondition::Good, "Good"},
        {CopyCondition::Worn, "Worn"},
        {CopyCondition::Damaged, "Damaged"},
        {CopyCondition::Lost, "Lost"},
    });
}

TEST(EnumTest, ConvertsCopyStatus) {
    expectAllNames<CopyStatus>({
        {CopyStatus::Available, "Available"},
        {CopyStatus::OnLoan, "OnLoan"},
        {CopyStatus::InRepair, "InRepair"},
        {CopyStatus::Lost, "Lost"},
        {CopyStatus::Withdrawn, "Withdrawn"},
    });
}

TEST(EnumTest, ConvertsMemberStatus) {
    expectAllNames<MemberStatus>({
        {MemberStatus::Active, "Active"},
        {MemberStatus::Suspended, "Suspended"},
        {MemberStatus::Expired, "Expired"},
        {MemberStatus::Closed, "Closed"},
    });
}

TEST(EnumTest, ConvertsLoanStatus) {
    expectAllNames<LoanStatus>({
        {LoanStatus::Active, "Active"},
        {LoanStatus::Returned, "Returned"},
        {LoanStatus::Cancelled, "Cancelled"},
    });
}

TEST(EnumTest, ConvertsReservationStatus) {
    expectAllNames<ReservationStatus>({
        {ReservationStatus::Pending, "Pending"},
        {ReservationStatus::Ready, "Ready"},
        {ReservationStatus::Fulfilled, "Fulfilled"},
        {ReservationStatus::Cancelled, "Cancelled"},
        {ReservationStatus::Expired, "Expired"},
    });
}

TEST(EnumTest, ConvertsFineStatus) {
    expectAllNames<FineStatus>({
        {FineStatus::Outstanding, "Outstanding"},
        {FineStatus::Paid, "Paid"},
        {FineStatus::Waived, "Waived"},
    });
}

TEST(EnumTest, ConvertsPaymentMethod) {
    expectAllNames<PaymentMethod>({
        {PaymentMethod::Cash, "Cash"},
        {PaymentMethod::Card, "Card"},
        {PaymentMethod::Online, "Online"},
    });
}

TEST(EnumTest, ConvertsPaymentStatus) {
    expectAllNames<PaymentStatus>({
        {PaymentStatus::Pending, "Pending"},
        {PaymentStatus::Completed, "Completed"},
        {PaymentStatus::Refunded, "Refunded"},
        {PaymentStatus::Failed, "Failed"},
    });
}

TEST(EnumTest, ConvertsAcquisitionStatus) {
    expectAllNames<AcquisitionStatus>({
        {AcquisitionStatus::Requested, "Requested"},
        {AcquisitionStatus::Approved, "Approved"},
        {AcquisitionStatus::Ordered, "Ordered"},
        {AcquisitionStatus::Received, "Received"},
        {AcquisitionStatus::Rejected, "Rejected"},
    });
}

TEST(EnumTest, ConvertsNotificationType) {
    expectAllNames<NotificationType>({
        {NotificationType::General, "General"},
        {NotificationType::DueSoon, "DueSoon"},
        {NotificationType::Overdue, "Overdue"},
        {NotificationType::ReservationReady, "ReservationReady"},
        {NotificationType::FineIssued, "FineIssued"},
    });
}

TEST(EnumTest, ConvertsEventType) {
    expectAllNames<EventType>({
        {EventType::MemberRegistered, "MemberRegistered"},
        {EventType::LoanCreated, "LoanCreated"},
        {EventType::LoanReturned, "LoanReturned"},
        {EventType::LoanRenewed, "LoanRenewed"},
        {EventType::FineIssued, "FineIssued"},
        {EventType::FinePaid, "FinePaid"},
        {EventType::ReservationCreated, "ReservationCreated"},
        {EventType::ReservationFulfilled, "ReservationFulfilled"},
        {EventType::CopyAdded, "CopyAdded"},
        {EventType::CopySentToRepair, "CopySentToRepair"},
    });
}

} // namespace

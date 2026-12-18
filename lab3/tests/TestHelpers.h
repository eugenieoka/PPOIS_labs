#pragma once

#include <string>

#include "library/core/Address.h"
#include "library/core/ContactInfo.h"
#include "library/core/ISBN.h"
#include "library/core/LibraryDate.h"
#include "library/core/Money.h"
#include "library/core/PersonName.h"
#include "library/catalog/Author.h"
#include "library/catalog/AudioBook.h"
#include "library/catalog/Book.h"
#include "library/catalog/ElectronicResource.h"
#include "library/catalog/Genre.h"
#include "library/catalog/Periodical.h"
#include "library/catalog/Publisher.h"
#include "library/catalog/RareBook.h"
#include "library/inventory/BookCopy.h"
#include "library/inventory/Bookcase.h"
#include "library/inventory/DamageReport.h"
#include "library/inventory/LibraryHall.h"
#include "library/inventory/RestorationJob.h"
#include "library/inventory/Shelf.h"
#include "library/members/AdultMember.h"
#include "library/members/ChildMember.h"
#include "library/members/LibraryCard.h"
#include "library/members/Reservation.h"
#include "library/members/StudentMember.h"
#include "library/circulation/FeePayment.h"
#include "library/circulation/Fine.h"
#include "library/circulation/FineSchedule.h"
#include "library/circulation/HomeLoan.h"
#include "library/circulation/InterlibraryLoan.h"
#include "library/circulation/ReadingRoomLoan.h"
#include "library/engagement/AcquisitionRequest.h"
#include "library/engagement/BookReview.h"
#include "library/engagement/Notification.h"
#include "library/analytics/LibraryEvent.h"
#include "library/staff/Cataloguer.h"
#include "library/staff/ChiefLibrarian.h"
#include "library/staff/CirculationLibrarian.h"
#include "library/staff/Librarian.h"
#include "library/staff/StaffDirectory.h"


namespace library::test {

inline LibraryDate date(int day = 15, int month = 11, int year = 2026) {
    return LibraryDate(day, month, year);
}

inline Money money(double amount = 100.0, const std::string& currency = "RUB") {
    return Money(amount, currency);
}

inline PersonName personName(const std::string& firstName = "Anna",
                             const std::string& lastName = "Smirnova") {
    return PersonName(firstName, lastName);
}

inline ContactInfo contact(const std::string& email = "anna@example.com",
                           const std::string& phone = "+7-900-000-00-02") {
    return ContactInfo(email, phone);
}

inline Address address(const std::string& street = "Main street",
                       const std::string& city = "Moscow",
                       const std::string& postalCode = "101000",
                       const std::string& building = "1") {
    return Address(street, city, postalCode, building);
}

inline ISBN isbn13() {
    return ISBN("9780306406157");
}

inline ISBN isbn10() {
    return ISBN("0306406152");
}

inline Genre genre(const std::string& code = "FIC", const std::string& name = "Fiction") {
    return Genre(code, name, "General fiction");
}

inline std::shared_ptr<Publisher> publisher(int64_t id = 1,
                                            const std::string& name = "Litera") {
    return std::make_shared<Publisher>(id, name, address(), contact());
}

inline std::shared_ptr<Author> author(int64_t id = 1, const std::string& firstName = "Leo",
                                      const std::string& lastName = "Tolstoy",
                                      const std::string& country = "Russia") {
    return std::make_shared<Author>(id, personName(firstName, lastName), "Classic writer",
                                    country);
}

inline std::shared_ptr<Book> book(int64_t id = 1, const std::string& title = "War and Peace",
                                  int publicationYear = 1869, const ISBN& isbnValue = isbn13()) {
    return std::make_shared<Book>(id, isbnValue, title, publisher(), genre(), publicationYear,
                                  "Russian", money(500.0), 1225, 1, "Hardcover");
}

inline std::shared_ptr<RareBook> rareBook(int64_t id = 2, bool insuranceRequired = true) {
    return std::make_shared<RareBook>(id, isbn10(), "First Edition", publisher(), genre(), 1869,
                                      "Russian", money(800.0), 500, 1, "Leather",
                                      money(5000.0), insuranceRequired, "Minor wear");
}

inline std::shared_ptr<AudioBook> audioBook(int64_t id = 3, int durationMinutes = 720) {
    return std::make_shared<AudioBook>(id, isbn10(), "War and Peace Audio", publisher(), genre(),
                                       1869, "Russian", money(400.0), 1225, 1, "Audio file",
                                       durationMinutes, "Ivan Petrov", "MP3");
}

inline std::shared_ptr<Periodical> periodical(int64_t id = 4, const std::string& frequency = "Monthly",
                                              int issueNumber = 5) {
    return std::make_shared<Periodical>(id, "Science Today", publisher(), genre(), 2026, "English",
                                        money(150.0), issueNumber, frequency, date(1, 11, 2026));
}

inline std::shared_ptr<ElectronicResource> electronicResource(int64_t id = 5,
                                                               int licenseCount = 3) {
    return std::make_shared<ElectronicResource>(
        id, "Digital Encyclopedia", publisher(), genre(), 2025, "English", money(300.0),
        "https://library.example.com/enc", "PDF", 12.5, licenseCount);
}

inline std::shared_ptr<BookCopy> bookCopy(int64_t id = 1, int64_t itemId = 1,
                                          const std::string& inventoryNumber = "INV-1",
                                          CopyCondition condition = CopyCondition::Good,
                                          const std::string& shelfCode = "S-1") {
    return std::make_shared<BookCopy>(id, book(itemId), inventoryNumber, condition, shelfCode,
                                      date());
}

inline std::shared_ptr<Shelf> shelf(int64_t id = 1, const std::string& code = "S-1",
                                    int capacity = 2) {
    return std::make_shared<Shelf>(id, code, capacity);
}

inline std::shared_ptr<Bookcase> bookcase(int64_t id = 1, const std::string& name = "B-1") {
    return std::make_shared<Bookcase>(id, name);
}

inline std::shared_ptr<LibraryHall> libraryHall(int64_t id = 1,
                                                const std::string& name = "Hall A") {
    return std::make_shared<LibraryHall>(id, name);
}

inline std::shared_ptr<DamageReport> damageReport(int64_t id = 1, int64_t copyId = 1) {
    return std::make_shared<DamageReport>(id, copyId, "Torn page", date(), money(100.0));
}

inline std::shared_ptr<RestorationJob> restorationJob(int64_t id = 1, int64_t copyId = 1) {
    return std::make_shared<RestorationJob>(id, copyId, "Ivan Restorer", date(1, 11, 2026),
                                            money(500.0));
}

inline LibraryCard libraryCard(int64_t memberId = 1, const std::string& cardNumber = "CARD-1",
                               LibraryDate issuedOn = date(1, 1, 2025),
                               LibraryDate expiresOn = date(1, 1, 2030)) {
    return LibraryCard(cardNumber, memberId, issuedOn, expiresOn);
}

inline std::shared_ptr<AdultMember> adultMember(int64_t id = 1,
                                                const std::string& occupation = "Engineer",
                                                const std::string& employer = "Acme") {
    return std::make_shared<AdultMember>(id, libraryCard(id, "CARD-" + std::to_string(id)),
                                         personName(), address(), contact(), date(), occupation,
                                         employer);
}

inline std::shared_ptr<StudentMember> studentMember(int64_t id = 2, double discountRate = 0.25) {
    return std::make_shared<StudentMember>(id, libraryCard(id, "CARD-" + std::to_string(id)),
                                           personName(), address(), contact(), date(), "MSU",
                                           "S-001", discountRate);
}

inline std::shared_ptr<ChildMember> childMember(int64_t id = 3) {
    return std::make_shared<ChildMember>(id, libraryCard(id, "CARD-" + std::to_string(id)),
                                         personName(), address(), contact(), date(),
                                         personName("Ivan", "Smirnov"),
                                         contact("guardian@example.com", "+7-900-000-00-03"));
}

inline std::shared_ptr<Reservation> reservation(int64_t id = 1, int64_t memberId = 1,
                                                int64_t itemId = 1,
                                                LibraryDate createdAt = date(1, 11, 2026),
                                                LibraryDate expiresOn = date(5, 11, 2026)) {
    return std::make_shared<Reservation>(id, memberId, itemId, createdAt, expiresOn);
}

inline FineSchedule fineSchedule(double daily = 10.0, double maximum = 500.0, int grace = 1,
                                 double multiplier = 1.5) {
    return FineSchedule(money(daily), money(maximum), grace, multiplier);
}

inline std::shared_ptr<HomeLoan> homeLoan(int64_t id = 1,
                                          LibraryDate borrowedOn = date(1, 11, 2026),
                                          LibraryDate dueOn = date(15, 11, 2026),
                                          int renewalLimit = 2) {
    return std::make_shared<HomeLoan>(id, 1, 1, borrowedOn, dueOn, renewalLimit);
}

inline std::shared_ptr<ReadingRoomLoan> readingRoomLoan(int64_t id = 2,
                                                         const std::string& room = "A-1") {
    return std::make_shared<ReadingRoomLoan>(id, 1, 1, date(1, 11, 2026), date(2, 11, 2026),
                                             room);
}

inline std::shared_ptr<InterlibraryLoan> interlibraryLoan(
    int64_t id = 3, const std::string& partner = "National Library", double fee = 50.0) {
    return std::make_shared<InterlibraryLoan>(id, 1, 1, date(1, 11, 2026), date(1, 12, 2026),
                                              partner, money(fee), date(1, 11, 2026));
}

inline std::shared_ptr<Fine> fine(int64_t id = 1, int64_t memberId = 1, int64_t loanId = 1,
                                  double amount = 100.0) {
    return std::make_shared<Fine>(id, memberId, loanId, money(amount), date());
}

inline std::shared_ptr<FeePayment> feePayment(int64_t id = 1, int64_t fineId = 1,
                                              double amount = 100.0,
                                              PaymentMethod method = PaymentMethod::Card) {
    return std::make_shared<FeePayment>(id, fineId, money(amount), method, date());
}

inline std::shared_ptr<BookReview> bookReview(int64_t id = 1, int64_t memberId = 1,
                                              int64_t itemId = 1, int rating = 5,
                                              const std::string& comment = "Great book",
                                              LibraryDate submittedOn = date()) {
    return std::make_shared<BookReview>(id, memberId, itemId, rating, comment, submittedOn);
}

inline std::shared_ptr<Notification> notification(
    int64_t id = 1, int64_t memberId = 1, NotificationType type = NotificationType::General,
    const std::string& subject = "Subject", const std::string& message = "Message",
    LibraryDate createdOn = date()) {
    return std::make_shared<Notification>(id, memberId, type, subject, message, createdOn);
}

inline std::shared_ptr<AcquisitionRequest> acquisitionRequest(
    int64_t id = 1, const std::string& title = "New Book",
    const std::string& authorName = "Author", const std::string& publisherName = "Publisher",
    int quantity = 3, double cost = 100.0, int64_t requestedBy = 7,
    LibraryDate requestedOn = date(1, 11, 2026)) {
    return std::make_shared<AcquisitionRequest>(id, title, authorName, publisherName, quantity,
                                                money(cost), requestedBy, requestedOn);
}

inline std::shared_ptr<LibraryEvent> libraryEvent(
    int64_t id = 1, EventType type = EventType::LoanCreated, int64_t entityId = 1,
    const std::string& description = "Library event", LibraryDate occurredOn = date()) {
    return std::make_shared<LibraryEvent>(id, type, entityId, description, occurredOn);
}

inline std::shared_ptr<Cataloguer> cataloguer(int64_t id = 1) {
    return std::make_shared<Cataloguer>(id, personName(), contact(), date());
}

inline std::shared_ptr<CirculationLibrarian> circulationLibrarian(
    int64_t id = 2, const std::string& deskNumber = "D-1") {
    return std::make_shared<CirculationLibrarian>(id, personName(), contact(), date(),
                                                  deskNumber);
}

inline std::shared_ptr<ChiefLibrarian> chiefLibrarian(
    int64_t id = 3, const std::string& department = "Acquisitions") {
    return std::make_shared<ChiefLibrarian>(id, personName(), contact(), date(), department);
}

} // namespace library::test

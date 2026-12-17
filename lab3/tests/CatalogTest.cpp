#include "TestHelpers.h"

#include <gtest/gtest.h>

#include <memory>

#include "library/catalog/AudioBook.h"
#include "library/catalog/Author.h"
#include "library/catalog/Book.h"
#include "library/catalog/ElectronicResource.h"
#include "library/catalog/Genre.h"
#include "library/catalog/LibraryCatalog.h"
#include "library/catalog/Periodical.h"
#include "library/catalog/Publisher.h"
#include "library/catalog/RareBook.h"
#include "library/catalog/SearchCriteria.h"
#include "library/exceptions/InvalidCatalogItemException.h"
#include "library/exceptions/InvalidIsbnException.h"
#include "library/exceptions/ItemNotFoundException.h"

namespace {

using namespace library;
using namespace library::test;

Book makeBook(int64_t id, const std::string& title, std::shared_ptr<Publisher> publisherValue,
              int year, Money price, int pages = 100, int edition = 1,
              const std::string& binding = "Hardcover") {
    return Book(id, isbn13(), title, std::move(publisherValue), genre(), year, "Russian", price,
                pages, edition, binding);
}

TEST(AuthorTest, ValidatesAndMatchesQueries) {
    const auto writer = author(1, "Leo", "Tolstoy", "Russia");

    EXPECT_EQ(writer->authorId(), 1);
    EXPECT_EQ(writer->name().fullName(), "Leo Tolstoy");
    EXPECT_EQ(writer->biography(), "Classic writer");
    EXPECT_EQ(writer->country(), "Russia");
    EXPECT_TRUE(writer->matches("tolstoy"));
    EXPECT_TRUE(writer->matches("RUSSIA"));
    EXPECT_FALSE(writer->matches("Pushkin"));
    EXPECT_EQ(writer->summary(), "Leo Tolstoy (Russia)");
    EXPECT_FALSE(writer->isForeignFor("russia"));
    EXPECT_TRUE(writer->isForeignFor("France"));
}

TEST(AuthorTest, RejectsInvalidData) {
    EXPECT_THROW(Author(0, personName(), "Bio", "Russia"), InvalidCatalogItemException);
    EXPECT_THROW(Author(1, personName(), "Bio", ""), InvalidCatalogItemException);
}

TEST(PublisherTest, UpdatesContactAndFormatsLabel) {
    auto company = publisher(1, "Litera");

    EXPECT_EQ(company->publisherId(), 1);
    EXPECT_EQ(company->name(), "Litera");
    EXPECT_EQ(company->address().city(), "Moscow");
    EXPECT_EQ(company->label(), "Litera (Moscow)");

    company->updateContact(contact("editor@litera.org", "8-800-555-35-35"));
    EXPECT_EQ(company->contact().email(), "editor@litera.org");
}

TEST(PublisherTest, RejectsInvalidData) {
    EXPECT_THROW(Publisher(0, "Litera", address(), contact()), InvalidCatalogItemException);
    EXPECT_THROW(Publisher(1, "", address(), contact()), InvalidCatalogItemException);
}

TEST(GenreTest, MatchesQueriesAndFormatsLabel) {
    const Genre fiction("FIC", "Fiction", "General fiction");

    EXPECT_EQ(fiction.code(), "FIC");
    EXPECT_EQ(fiction.name(), "Fiction");
    EXPECT_EQ(fiction.description(), "General fiction");
    EXPECT_TRUE(fiction.matches("fic"));
    EXPECT_TRUE(fiction.matches("fiction"));
    EXPECT_FALSE(fiction.matches("science"));
    EXPECT_EQ(fiction.label(), "FIC - Fiction");
}

TEST(GenreTest, RejectsEmptyCodeOrName) {
    EXPECT_THROW(Genre("", "Fiction", "Description"), InvalidCatalogItemException);
    EXPECT_THROW(Genre("FIC", "", "Description"), InvalidCatalogItemException);
}

TEST(CatalogItemTest, ExposesCommonMetadataAndBehaviours) {
    const auto item = book();

    EXPECT_EQ(item->itemId(), 1);
    EXPECT_EQ(item->title(), "War and Peace");
    EXPECT_EQ(item->publisher()->name(), "Litera");
    EXPECT_EQ(item->genre().code(), "FIC");
    EXPECT_EQ(item->publicationYear(), 1869);
    EXPECT_EQ(item->language(), "Russian");
    EXPECT_EQ(item->replacementPrice().amount(), 500.0);
    EXPECT_EQ(item->itemType(), "Book");
    EXPECT_FALSE(item->isDigital());
    EXPECT_EQ(item->summary(), "War and Peace [Book, 1869]");
    EXPECT_EQ(item->citation(), "Unknown author. War and Peace. Litera, 1869.");
    EXPECT_EQ(item->ageInYears(2026), 157);
    EXPECT_EQ(item->replacementFee(1.5).amount(), 750.0);
}

TEST(CatalogItemTest, RejectsInvalidCommonData) {
    EXPECT_THROW(makeBook(0, "Title", publisher(), 2000, money()), InvalidCatalogItemException);
    EXPECT_THROW(makeBook(1, "", publisher(), 2000, money()), InvalidCatalogItemException);
    EXPECT_THROW(makeBook(1, "Title", nullptr, 2000, money()), InvalidCatalogItemException);
    EXPECT_THROW(makeBook(1, "Title", publisher(), 1400, money()), InvalidCatalogItemException);
    EXPECT_THROW(makeBook(1, "Title", publisher(), 2200, money()), InvalidCatalogItemException);
    EXPECT_THROW(makeBook(1, "Title", publisher(), 2000, Money(-1.0, "RUB")),
                 InvalidCatalogItemException);

    EXPECT_THROW(Book(1, isbn13(), "Title", publisher(), genre(), 2000, "", money(), 100, 1,
                      "Hardcover"),
                 InvalidCatalogItemException);
}

TEST(CatalogItemTest, RejectsImpossibleAgeAndNegativeMultiplier) {
    const auto item = book();

    EXPECT_THROW(static_cast<void>(item->ageInYears(1800)), InvalidCatalogItemException);
    EXPECT_THROW(item->replacementFee(-0.1), InvalidCatalogItemException);
}

TEST(BookTest, LinksAuthorsAndBuildsCitation) {
    auto item = book();
    const auto first = author(1, "Leo", "Tolstoy");
    const auto second = author(2, "Nikolai", "Gogol");

    EXPECT_EQ(item->primaryAuthor(), nullptr);
    EXPECT_EQ(item->authorNames(), "Unknown author");
    EXPECT_EQ(item->isbn().format(), "978-0-306-40615-7");
    EXPECT_EQ(item->pages(), 1225);
    EXPECT_EQ(item->edition(), 1);
    EXPECT_EQ(item->binding(), "Hardcover");

    item->addAuthor(first);
    item->addAuthor(second);
    EXPECT_EQ(item->primaryAuthor()->authorId(), 1);
    EXPECT_EQ(item->authorNames(), "Leo Tolstoy, Nikolai Gogol");
    EXPECT_TRUE(item->matchesAuthor("gogol"));
    EXPECT_FALSE(item->matchesAuthor("Pushkin"));
    EXPECT_EQ(item->citation(), "Leo Tolstoy, Nikolai Gogol. War and Peace. Litera, 1869.");
    EXPECT_EQ(item->authors().size(), 2U);
}

TEST(BookTest, RejectsDuplicateNullAuthorAndInvalidMetadata) {
    auto item = book();

    EXPECT_THROW(item->addAuthor(nullptr), InvalidCatalogItemException);
    item->addAuthor(author(1));
    EXPECT_THROW(item->addAuthor(author(1)), InvalidCatalogItemException);

    EXPECT_THROW(makeBook(1, "Title", publisher(), 2000, money(), 0), InvalidCatalogItemException);
    EXPECT_THROW(makeBook(1, "Title", publisher(), 2000, money(), 100, 0),
                 InvalidCatalogItemException);
    EXPECT_THROW(makeBook(1, "Title", publisher(), 2000, money(), 100, 1, ""),
                 InvalidCatalogItemException);
}

TEST(RareBookTest, CalculatesInsuranceAndSpecialHandling) {
    const auto insured = rareBook(2, true);
    const auto uninsured = rareBook(3, false);

    EXPECT_EQ(insured->estimatedValue().amount(), 5000.0);
    EXPECT_TRUE(insured->insuranceRequired());
    EXPECT_EQ(insured->restorationNotes(), "Minor wear");
    EXPECT_EQ(insured->insurancePremium().amount(), 100.0);
    EXPECT_TRUE(insured->requiresSpecialHandling());
    EXPECT_EQ(insured->itemType(), "RareBook");
    EXPECT_EQ(insured->summary(), "First Edition [RareBook, 1869], value 5000.00 RUB");

    EXPECT_EQ(uninsured->insurancePremium().amount(), 0.0);
    EXPECT_FALSE(uninsured->insuranceRequired());
}

TEST(RareBookTest, RejectsNegativeEstimatedValue) {
    EXPECT_THROW(RareBook(2, isbn10(), "First Edition", publisher(), genre(), 1869, "Russian",
                          money(800.0), 500, 1, "Leather", Money(-10.0, "RUB"), true, "Notes"),
                 InvalidCatalogItemException);
}

TEST(AudioBookTest, CalculatesListeningDuration) {
    const auto longBook = audioBook(3, 720);
    const auto shortBook = audioBook(4, 60);

    EXPECT_EQ(longBook->durationMinutes(), 720);
    EXPECT_EQ(longBook->narrator(), "Ivan Petrov");
    EXPECT_EQ(longBook->mediaFormat(), "MP3");
    EXPECT_NEAR(longBook->listeningHours(), 12.0, 1e-9);
    EXPECT_TRUE(longBook->isLongListen());
    EXPECT_FALSE(shortBook->isLongListen());
    EXPECT_EQ(longBook->itemType(), "AudioBook");
    EXPECT_EQ(longBook->summary(), "War and Peace Audio [AudioBook, 1869], narrated by Ivan Petrov");
}

TEST(AudioBookTest, RejectsInvalidAudioMetadata) {
    EXPECT_THROW(AudioBook(3, isbn10(), "Title", publisher(), genre(), 1869, "Russian", money(),
                           100, 1, "Audio", 0, "Narrator", "MP3"),
                 InvalidCatalogItemException);
    EXPECT_THROW(AudioBook(3, isbn10(), "Title", publisher(), genre(), 1869, "Russian", money(),
                           100, 1, "Audio", 60, "", "MP3"),
                 InvalidCatalogItemException);
    EXPECT_THROW(AudioBook(3, isbn10(), "Title", publisher(), genre(), 1869, "Russian", money(),
                           100, 1, "Audio", 60, "Narrator", ""),
                 InvalidCatalogItemException);
}

TEST(PeriodicalTest, ComputesNextIssueForEveryFrequency) {
    EXPECT_EQ(periodical(4, "Daily")->nextIssueDate().toString(), "02.11.2026");
    EXPECT_EQ(periodical(4, "Weekly")->nextIssueDate().toString(), "08.11.2026");
    EXPECT_EQ(periodical(4, "monthly")->nextIssueDate().toString(), "01.12.2026");
    EXPECT_EQ(periodical(4, "Quarterly")->nextIssueDate().toString(), "31.01.2027");
    EXPECT_EQ(periodical(4, "Annual")->nextIssueDate().toString(), "01.11.2027");
}

TEST(PeriodicalTest, ChecksCurrentFlagAndMetadata) {
    const auto magazine = periodical(4, "Monthly", 5);

    EXPECT_EQ(magazine->issueNumber(), 5);
    EXPECT_EQ(magazine->frequency(), "Monthly");
    EXPECT_EQ(magazine->issueDate().toString(), "01.11.2026");
    EXPECT_TRUE(magazine->isCurrent(date(1, 11, 2026)));
    EXPECT_TRUE(magazine->isCurrent(date(1, 12, 2026)));
    EXPECT_FALSE(magazine->isCurrent(date(2, 12, 2026)));
    EXPECT_EQ(magazine->itemType(), "Periodical");
    EXPECT_EQ(magazine->summary(), "Science Today [Periodical, 2026], issue 5");
    EXPECT_FALSE(magazine->matchesAuthor("Tolstoy"));
}

TEST(PeriodicalTest, RejectsBadIssueAndFrequency) {
    EXPECT_THROW(periodical(4, "Monthly", 0), InvalidCatalogItemException);
    EXPECT_THROW(periodical(4, "Hourly", 1), InvalidCatalogItemException);
}

TEST(ElectronicResourceTest, ChecksAvailabilityByLicenses) {
    const auto resource = electronicResource(5, 3);

    EXPECT_EQ(resource->resourceUrl(), "https://library.example.com/enc");
    EXPECT_EQ(resource->fileFormat(), "PDF");
    EXPECT_EQ(resource->sizeMb(), 12.5);
    EXPECT_EQ(resource->licenseCount(), 3);
    EXPECT_TRUE(resource->isDigital());
    EXPECT_FALSE(resource->canProvide(-1));
    EXPECT_TRUE(resource->canProvide(0));
    EXPECT_TRUE(resource->canProvide(2));
    EXPECT_FALSE(resource->canProvide(3));
    EXPECT_EQ(resource->itemType(), "ElectronicResource");
    EXPECT_EQ(resource->summary(), "Digital Encyclopedia [ElectronicResource, 2025], PDF");
}

TEST(ElectronicResourceTest, RejectsInvalidResourceData) {
    EXPECT_THROW(ElectronicResource(5, "Title", publisher(), genre(), 2025, "English", money(),
                                    "ftp://example.com/file", "PDF", 1.0, 1),
                 InvalidCatalogItemException);
    EXPECT_THROW(ElectronicResource(5, "Title", publisher(), genre(), 2025, "English", money(),
                                    "https://example.com/file", "", 1.0, 1),
                 InvalidCatalogItemException);
    EXPECT_THROW(ElectronicResource(5, "Title", publisher(), genre(), 2025, "English", money(),
                                    "https://example.com/file", "PDF", 0.0, 1),
                 InvalidCatalogItemException);
    EXPECT_THROW(ElectronicResource(5, "Title", publisher(), genre(), 2025, "English", money(),
                                    "https://example.com/file", "PDF", 1.0, 0),
                 InvalidCatalogItemException);
}

TEST(SearchCriteriaTest, MatchesByKeywordAuthorGenreAndYears) {
    auto item = book(1, "War and Peace", 1869);
    item->addAuthor(author(1, "Leo", "Tolstoy"));

    SearchCriteria criteria;
    EXPECT_TRUE(criteria.isEmpty());
    EXPECT_EQ(criteria.describe(), "Any item");
    EXPECT_TRUE(criteria.matches(*item));

    criteria.withKeyword("war").withAuthor("tolstoy").withGenre("fic").withYearRange(1800, 1900);
    EXPECT_FALSE(criteria.isEmpty());
    EXPECT_TRUE(criteria.matches(*item));
    EXPECT_EQ(criteria.describe(),
              "title~war; author~tolstoy; genre=fic; years=1800-1900");
}

TEST(SearchCriteriaTest, RejectsNonMatchingItems) {
    auto item = book(1, "War and Peace", 1869);
    item->addAuthor(author(1, "Leo", "Tolstoy"));

    EXPECT_FALSE(SearchCriteria().withKeyword("crime").matches(*item));
    EXPECT_FALSE(SearchCriteria().withAuthor("gogol").matches(*item));
    EXPECT_FALSE(SearchCriteria().withGenre("sci").matches(*item));
    EXPECT_FALSE(SearchCriteria().withYearRange(1900, 2000).matches(*item));
    EXPECT_FALSE(SearchCriteria().withYearRange(1800, 1850).matches(*item));
    EXPECT_EQ(SearchCriteria().withGenre("fic").describe(), "genre=fic");
    EXPECT_EQ(SearchCriteria().withAuthor("tolstoy").describe(), "author~tolstoy");
}

TEST(SearchCriteriaTest, RejectsInvalidYearRange) {
    SearchCriteria criteria;

    EXPECT_THROW(criteria.withYearRange(2000, 1990), InvalidCatalogItemException);
    EXPECT_THROW(criteria.withYearRange(0, 2000), InvalidCatalogItemException);
    EXPECT_THROW(criteria.withYearRange(2000, 0), InvalidCatalogItemException);
}

TEST(LibraryCatalogTest, AddsFindsAndRemovesItems) {
    LibraryCatalog catalog;
    auto item = book();
    item->addAuthor(author(1));

    catalog.addItem(item);
    catalog.addItem(periodical());
    EXPECT_EQ(catalog.totalItems(), 2U);
    EXPECT_EQ(catalog.findById(1)->title(), "War and Peace");
    EXPECT_EQ(catalog.findByTitle("peace").size(), 1U);
    EXPECT_EQ(catalog.findByAuthor("tolstoy").size(), 1U);
    EXPECT_EQ(catalog.findByIsbn("978-0-306-40615-7")->itemId(), 1);
    EXPECT_EQ(catalog.countByType("Book"), 1U);
    EXPECT_EQ(catalog.countByType("Periodical"), 1U);
    EXPECT_EQ(catalog.items().size(), 2U);

    catalog.removeItem(4);
    EXPECT_EQ(catalog.totalItems(), 1U);
    EXPECT_THROW(catalog.findById(4), ItemNotFoundException);
    EXPECT_THROW(catalog.removeItem(4), ItemNotFoundException);
    EXPECT_THROW(catalog.addItem(nullptr), InvalidCatalogItemException);
    EXPECT_THROW(catalog.addItem(book()), InvalidCatalogItemException);

    catalog.clear();
    EXPECT_TRUE(catalog.items().empty());
}

TEST(LibraryCatalogTest, SearchesByCriteriaAndReportsMissingIsbn) {
    LibraryCatalog catalog;
    auto item = book();
    item->addAuthor(author(1));
    catalog.addItem(item);

    const std::vector<std::shared_ptr<CatalogItem>> found =
        catalog.search(SearchCriteria().withKeyword("peace").withYearRange(1800, 1900));
    EXPECT_EQ(found.size(), 1U);
    EXPECT_TRUE(catalog.search(SearchCriteria().withKeyword("crime")).empty());

    EXPECT_THROW(catalog.findByIsbn("0306406152"), ItemNotFoundException);
    EXPECT_THROW(catalog.findByIsbn("invalid"), InvalidIsbnException);
}

} // namespace

#include "library/catalog/Book.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>

namespace library {

Book::Book(int64_t itemId, ISBN isbn, std::string title, std::shared_ptr<Publisher> publisher,
           Genre genre, int publicationYear, std::string language, Money replacementPrice,
           int pages, int edition, std::string binding)
    : CatalogItem(itemId, std::move(title), std::move(publisher), std::move(genre),
                  publicationYear, std::move(language), std::move(replacementPrice)),
      isbn_(std::move(isbn)),
      pages_(pages),
      edition_(edition),
      binding_(std::move(binding)) {
    if (pages_ < constants::kMinPages) {
        throw InvalidCatalogItemException("Book pages must be positive");
    }
    if (edition_ < constants::kMinEdition) {
        throw InvalidCatalogItemException("Book edition must be positive");
    }
    if (binding_.empty()) {
        throw InvalidCatalogItemException("Book binding must not be empty");
    }
}

void Book::addAuthor(std::shared_ptr<Author> author) {
    if (!author) {
        throw InvalidCatalogItemException("Book author must not be null");
    }
    for (const auto& existing : authors_) {
        if (existing->authorId() == author->authorId()) {
            throw InvalidCatalogItemException("Book author is already linked");
        }
    }
    authors_.push_back(std::move(author));
}

std::shared_ptr<Author> Book::primaryAuthor() const {
    return authors_.empty() ? nullptr : authors_.front();
}

std::string Book::authorNames() const {
    if (authors_.empty()) {
        return "Unknown author";
    }
    std::string result;
    for (std::size_t index = 0; index < authors_.size(); ++index) {
        if (index > 0) {
            result += ", ";
        }
        result += authors_[index]->name().fullName();
    }
    return result;
}

bool Book::matchesAuthor(const std::string& query) const {
    for (const auto& author : authors_) {
        if (author->matches(query)) {
            return true;
        }
    }
    return false;
}

std::string Book::itemType() const {
    return "Book";
}

std::string Book::citation() const {
    return authorNames() + ". " + title() + ". " + publisher()->name() + ", " +
           std::to_string(publicationYear()) + ".";
}

} // namespace library

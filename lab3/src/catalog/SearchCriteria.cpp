#include "library/catalog/SearchCriteria.h"

#include "library/catalog/CatalogItem.h"
#include "library/core/TextUtils.h"
#include "library/exceptions/InvalidCatalogItemException.h"

#include <utility>
#include <vector>

namespace library {

SearchCriteria& SearchCriteria::withKeyword(std::string keyword) {
    keyword_ = std::move(keyword);
    return *this;
}

SearchCriteria& SearchCriteria::withAuthor(std::string authorName) {
    authorName_ = std::move(authorName);
    return *this;
}

SearchCriteria& SearchCriteria::withGenre(std::string genreCode) {
    genreCode_ = std::move(genreCode);
    return *this;
}

SearchCriteria& SearchCriteria::withYearRange(int yearFrom, int yearTo) {
    if (yearFrom > yearTo || yearFrom <= 0 || yearTo <= 0) {
        throw InvalidCatalogItemException("Search year range is invalid");
    }
    yearFrom_ = yearFrom;
    yearTo_ = yearTo;
    return *this;
}

bool SearchCriteria::isEmpty() const noexcept {
    return keyword_.empty() && authorName_.empty() && genreCode_.empty() && yearFrom_ == 0 &&
           yearTo_ == 0;
}

bool SearchCriteria::matches(const CatalogItem& item) const {
    if (!text::containsIgnoreCase(item.title(), keyword_)) {
        return false;
    }
    if (!authorName_.empty() && !item.matchesAuthor(authorName_)) {
        return false;
    }
    if (!genreCode_.empty() && !item.genre().matches(genreCode_)) {
        return false;
    }
    if (yearFrom_ != 0 && item.publicationYear() < yearFrom_) {
        return false;
    }
    return yearTo_ == 0 || item.publicationYear() <= yearTo_;
}

std::string SearchCriteria::describe() const {
    if (isEmpty()) {
        return "Any item";
    }
    std::vector<std::string> parts;
    if (!keyword_.empty()) {
        parts.push_back("title~" + keyword_);
    }
    if (!authorName_.empty()) {
        parts.push_back("author~" + authorName_);
    }
    if (!genreCode_.empty()) {
        parts.push_back("genre=" + genreCode_);
    }
    if (yearFrom_ != 0) {
        parts.push_back("years=" + std::to_string(yearFrom_) + "-" + std::to_string(yearTo_));
    }
    std::string result;
    for (std::size_t index = 0; index < parts.size(); ++index) {
        if (index > 0) {
            result += "; ";
        }
        result += parts[index];
    }
    return result;
}

} // namespace library

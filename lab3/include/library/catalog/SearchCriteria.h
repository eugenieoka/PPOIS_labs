#pragma once

#include <string>

namespace library {

class CatalogItem;

class SearchCriteria {
public:
    SearchCriteria() = default;

    SearchCriteria& withKeyword(std::string keyword);
    SearchCriteria& withAuthor(std::string authorName);
    SearchCriteria& withGenre(std::string genreCode);
    SearchCriteria& withYearRange(int yearFrom, int yearTo);

    [[nodiscard]] bool isEmpty() const noexcept;
    [[nodiscard]] bool matches(const CatalogItem& item) const;
    [[nodiscard]] std::string describe() const;

private:
    std::string keyword_;
    std::string authorName_;
    std::string genreCode_;
    int yearFrom_ = 0;
    int yearTo_ = 0;
};

} // namespace library

#pragma once

#include <string>

#include "library/catalog/CatalogItem.h"
#include "library/core/LibraryDate.h"

namespace library {

class Periodical : public CatalogItem {
public:
    Periodical(int64_t itemId, std::string title, std::shared_ptr<Publisher> publisher,
               Genre genre, int publicationYear, std::string language, Money replacementPrice,
               int issueNumber, std::string frequency, LibraryDate issueDate);

    [[nodiscard]] int issueNumber() const noexcept { return issueNumber_; }
    [[nodiscard]] const std::string& frequency() const noexcept { return frequency_; }
    [[nodiscard]] const LibraryDate& issueDate() const noexcept { return issueDate_; }

    [[nodiscard]] LibraryDate nextIssueDate() const;
    [[nodiscard]] bool isCurrent(const LibraryDate& today) const noexcept;
    [[nodiscard]] std::string itemType() const override;
    [[nodiscard]] std::string summary() const override;

private:
    int issueNumber_ = 0;
    std::string frequency_;
    LibraryDate issueDate_;
};

} // namespace library

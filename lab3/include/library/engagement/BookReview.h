#pragma once

#include <cstdint>
#include <string>

#include "library/core/LibraryDate.h"

namespace library {

class BookReview {
public:
    BookReview(int64_t reviewId, int64_t memberId, int64_t itemId, int rating,
               std::string comment, LibraryDate submittedOn);

    [[nodiscard]] int64_t reviewId() const noexcept { return reviewId_; }
    [[nodiscard]] int64_t memberId() const noexcept { return memberId_; }
    [[nodiscard]] int64_t itemId() const noexcept { return itemId_; }
    [[nodiscard]] int rating() const noexcept { return rating_; }
    [[nodiscard]] const std::string& comment() const noexcept { return comment_; }
    [[nodiscard]] const LibraryDate& submittedOn() const noexcept { return submittedOn_; }

    [[nodiscard]] bool isPositive() const noexcept;
    [[nodiscard]] bool matchesItem(int64_t itemId) const noexcept;
    void updateRating(int newRating);
    [[nodiscard]] std::string summary() const;

private:
    int64_t reviewId_ = 0;
    int64_t memberId_ = 0;
    int64_t itemId_ = 0;
    int rating_ = 0;
    std::string comment_;
    LibraryDate submittedOn_;
};

} // namespace library

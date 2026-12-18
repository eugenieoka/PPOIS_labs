#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "library/engagement/BookReview.h"

namespace library {

class ReviewCollector {
public:
    [[nodiscard]] std::shared_ptr<BookReview> submitReview(int64_t memberId, int64_t itemId,
                                                           int rating, std::string comment,
                                                           LibraryDate submittedOn);
    [[nodiscard]] std::shared_ptr<BookReview> findById(int64_t reviewId) const;
    [[nodiscard]] std::vector<std::shared_ptr<BookReview>> reviewsForItem(int64_t itemId) const;
    [[nodiscard]] std::vector<std::shared_ptr<BookReview>> reviewsByMember(int64_t memberId) const;
    [[nodiscard]] double averageRatingFor(int64_t itemId) const noexcept;
    [[nodiscard]] std::vector<std::shared_ptr<BookReview>> positiveReviewsFor(int64_t itemId) const;
    void removeReview(int64_t reviewId);
    [[nodiscard]] std::size_t totalReviews() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<BookReview>>& reviews() const noexcept {
        return reviews_;
    }

private:
    std::vector<std::shared_ptr<BookReview>> reviews_;
    int64_t nextReviewId_ = 1;
};

} // namespace library

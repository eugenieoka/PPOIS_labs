#include "library/engagement/ReviewCollector.h"

#include "library/exceptions/InvalidReviewException.h"

#include <algorithm>
#include <utility>

namespace library {

std::shared_ptr<BookReview> ReviewCollector::submitReview(int64_t memberId, int64_t itemId,
                                                          int rating, std::string comment,
                                                          LibraryDate submittedOn) {
    auto review = std::make_shared<BookReview>(nextReviewId_, memberId, itemId, rating,
                                               std::move(comment), submittedOn);
    ++nextReviewId_;
    reviews_.push_back(review);
    return review;
}

std::shared_ptr<BookReview> ReviewCollector::findById(int64_t reviewId) const {
    for (const auto& review : reviews_) {
        if (review->reviewId() == reviewId) {
            return review;
        }
    }
    throw InvalidReviewException("Review not found: #" + std::to_string(reviewId));
}

std::vector<std::shared_ptr<BookReview>> ReviewCollector::reviewsForItem(int64_t itemId) const {
    std::vector<std::shared_ptr<BookReview>> matches;
    for (const auto& review : reviews_) {
        if (review->matchesItem(itemId)) {
            matches.push_back(review);
        }
    }
    return matches;
}

std::vector<std::shared_ptr<BookReview>> ReviewCollector::reviewsByMember(int64_t memberId) const {
    std::vector<std::shared_ptr<BookReview>> matches;
    for (const auto& review : reviews_) {
        if (review->memberId() == memberId) {
            matches.push_back(review);
        }
    }
    return matches;
}

double ReviewCollector::averageRatingFor(int64_t itemId) const noexcept {
    int total = 0;
    int count = 0;
    for (const auto& review : reviews_) {
        if (review->matchesItem(itemId)) {
            total += review->rating();
            ++count;
        }
    }
    if (count == 0) {
        return 0.0;
    }
    return static_cast<double>(total) / static_cast<double>(count);
}

std::vector<std::shared_ptr<BookReview>> ReviewCollector::positiveReviewsFor(
    int64_t itemId) const {
    std::vector<std::shared_ptr<BookReview>> matches;
    for (const auto& review : reviews_) {
        if (review->matchesItem(itemId) && review->isPositive()) {
            matches.push_back(review);
        }
    }
    return matches;
}

void ReviewCollector::removeReview(int64_t reviewId) {
    const auto it = std::find_if(reviews_.begin(), reviews_.end(),
                                 [reviewId](const std::shared_ptr<BookReview>& review) {
                                     return review->reviewId() == reviewId;
                                 });
    if (it == reviews_.end()) {
        throw InvalidReviewException("Review not found: #" + std::to_string(reviewId));
    }
    reviews_.erase(it);
}

std::size_t ReviewCollector::totalReviews() const noexcept {
    return reviews_.size();
}

} // namespace library

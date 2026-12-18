#include "library/engagement/BookReview.h"

#include "library/Constants.h"
#include "library/exceptions/InvalidRatingException.h"
#include "library/exceptions/InvalidReviewException.h"

#include <utility>

namespace library {
namespace {

void ensureValidRating(int rating) {
    if (rating < constants::kMinRating || rating > constants::kMaxRating) {
        throw InvalidRatingException("Review rating must be within 1..5");
    }
}

void ensureValidComment(const std::string& comment) {
    const std::size_t minimum = static_cast<std::size_t>(constants::kMinReviewLength);
    const std::size_t maximum = static_cast<std::size_t>(constants::kMaxReviewLength);
    if (comment.size() < minimum || comment.size() > maximum) {
        throw InvalidReviewException("Review comment length is invalid");
    }
}

} // namespace

BookReview::BookReview(int64_t reviewId, int64_t memberId, int64_t itemId, int rating,
                       std::string comment, LibraryDate submittedOn)
    : reviewId_(reviewId),
      memberId_(memberId),
      itemId_(itemId),
      rating_(rating),
      comment_(std::move(comment)),
      submittedOn_(submittedOn) {
    if (reviewId_ <= 0 || memberId_ <= 0 || itemId_ <= 0) {
        throw InvalidReviewException("Review ids must be positive");
    }
    ensureValidRating(rating_);
    ensureValidComment(comment_);
}

bool BookReview::isPositive() const noexcept {
    return rating_ >= constants::kPositiveRatingThreshold;
}

bool BookReview::matchesItem(int64_t itemId) const noexcept {
    return itemId_ == itemId;
}

void BookReview::updateRating(int newRating) {
    ensureValidRating(newRating);
    rating_ = newRating;
}

std::string BookReview::summary() const {
    return "Review #" + std::to_string(reviewId_) + ": " + std::to_string(rating_) + "/5 - " +
           comment_;
}

} // namespace library

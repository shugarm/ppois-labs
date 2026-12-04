#include "audio/rating.hpp"

#include <utility>

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"

namespace audio {

namespace {

void checkStars(int stars) {
    if (stars < limits::kMinRating || stars > limits::kMaxRating) {
        throw InvalidRatingException("stars must be between 1 and 5");
    }
}

}  // namespace

Rating::Rating(int stars, std::string comment) : stars_(stars), comment_(std::move(comment)) { checkStars(stars_); }

void Rating::update(int newStars) {
    checkStars(newStars);
    stars_ = newStars;
}

bool Rating::isPositive() const { return stars_ >= limits::kPositiveRating; }

bool Rating::hasComment() const { return !comment_.empty(); }

}  // namespace audio

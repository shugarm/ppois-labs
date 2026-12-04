#include "audio/review.hpp"

#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

Review::Review(std::shared_ptr<Listener> author, std::shared_ptr<Track> track, Rating rating)
    : author_(std::move(author)), track_(std::move(track)), rating_(std::move(rating)) {
    if (!author_ || !track_) {
        throw InvalidValueException("review needs an author and a track");
    }
}

bool Review::isPositive() const { return rating_.isPositive(); }

void Review::edit(int stars, const std::string& comment) { rating_ = Rating(stars, comment); }

std::string Review::summary() const {
    return author_->name() + " rated \"" + track_->title() + "\" " + std::to_string(rating_.stars()) + "/5";
}

void Review::voteHelpful() { ++helpfulVotes_; }

void Review::setYear(int newYear) {
    requirePositive(newYear, "year");
    year_ = newYear;
}

}  // namespace audio

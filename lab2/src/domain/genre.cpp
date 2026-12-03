#include "audio/genre.hpp"

#include <utility>

#include "audio/constants.hpp"
#include "audio/validation.hpp"

namespace audio {

Genre::Genre(std::string name, std::string description) : name_(std::move(name)), description_(std::move(description)) {
    requireNonEmpty(name_, "genre name");
}

void Genre::increasePopularity(int points) {
    requirePositive(points, "points");
    popularity_ += points;
}

bool Genre::isMainstream() const { return popularity_ >= limits::kMainstreamPopularity; }

bool Genre::matches(const std::string& title) const { return toLower(name_) == toLower(title); }

void Genre::updateDescription(const std::string& text) { description_ = text; }

void Genre::setParent(const std::string& parent) { parentName_ = parent; }

bool Genre::isSubgenre() const { return !parentName_.empty(); }

void Genre::setOriginYear(int year) {
    requirePositive(year, "origin year");
    originYear_ = year;
}

}  // namespace audio

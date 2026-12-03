#include "audio/artist.hpp"

#include <utility>

#include "audio/validation.hpp"

namespace audio {

Artist::Artist(const std::string& name, int birthYear, const std::string& country, std::string stageName)
    : Person(name, birthYear, country), stageName_(std::move(stageName)) {
    requireNonEmpty(stageName_, "stage name");
}

void Artist::releaseAlbum() { ++albumsReleased_; }

void Artist::changeStageName(const std::string& newName) {
    requireNonEmpty(newName, "stage name");
    stageName_ = newName;
}

bool Artist::isKnownAs(const std::string& title) const { return toLower(stageName_) == toLower(title); }

std::string Artist::describe() const { return stageName_ + " / " + Person::describe(); }

void Artist::updateBiography(const std::string& text) { biography_ = text; }

void Artist::addListeners(int count) {
    requirePositive(count, "listeners");
    monthlyListeners_ += count;
}

}  // namespace audio

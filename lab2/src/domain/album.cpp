#include "audio/album.hpp"

#include <algorithm>
#include <numeric>
#include <utility>

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

Album::Album(std::string title, int year, std::shared_ptr<Artist> artist)
    : title_(std::move(title)), year_(year), artist_(std::move(artist)) {
    requireNonEmpty(title_, "album title");
    requirePositive(year_, "album year");
    if (!artist_) {
        throw InvalidValueException("album artist must not be null");
    }
}

void Album::addTrack(const std::shared_ptr<Track>& track) {
    if (!track) {
        throw InvalidValueException("track must not be null");
    }
    if (findTrack(track->title())) {
        throw DuplicateEntryException("track already in album: " + track->title());
    }
    tracks_.push_back(track);
}

void Album::removeTrack(const std::string& trackTitle) {
    auto found = std::find(tracks_.begin(), tracks_.end(), findTrack(trackTitle));
    if (found == tracks_.end()) {
        throw NotFoundException("track not found: " + trackTitle);
    }
    tracks_.erase(found);
}

std::shared_ptr<Track> Album::findTrack(const std::string& trackTitle) const {
    for (const auto& track : tracks_) {
        if (toLower(track->title()) == toLower(trackTitle)) {
            return track;
        }
    }
    return nullptr;
}

int Album::trackCount() const { return static_cast<int>(tracks_.size()); }

int Album::totalDurationSeconds() const {
    return std::accumulate(tracks_.begin(), tracks_.end(), 0, [](int total, const std::shared_ptr<Track>& track) {
        return total + track->durationSeconds();
    });
}

bool Album::isLongPlay() const {
    return totalDurationSeconds() >= limits::kLongPlayMinutes * limits::kSecondsPerMinute;
}

void Album::changeLabel(const std::string& newLabel) {
    requireNonEmpty(newLabel, "label");
    label_ = newLabel;
}

void Album::markCompilation() { compilation_ = true; }

}  // namespace audio

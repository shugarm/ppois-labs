#include "audio/library.hpp"

#include <algorithm>
#include <numeric>
#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

Library::Library(std::string name) : name_(std::move(name)) { requireNonEmpty(name_, "library name"); }

void Library::addTrack(const std::shared_ptr<Track>& track) {
    if (!track) {
        throw InvalidValueException("track must not be null");
    }
    if (findTrack(track->title())) {
        throw DuplicateEntryException("track already in library: " + track->title());
    }
    tracks_.push_back(track);
}

void Library::removeTrack(const std::string& title) {
    auto found = std::find(tracks_.begin(), tracks_.end(), findTrack(title));
    if (found == tracks_.end()) {
        throw NotFoundException("track not found: " + title);
    }
    tracks_.erase(found);
}

std::shared_ptr<Track> Library::findTrack(const std::string& title) const {
    for (const auto& track : tracks_) {
        if (toLower(track->title()) == toLower(title)) {
            return track;
        }
    }
    return nullptr;
}

void Library::addAlbum(const std::shared_ptr<Album>& album) {
    if (!album) {
        throw InvalidValueException("album must not be null");
    }
    albums_.push_back(album);
}

void Library::addArtist(const std::shared_ptr<Artist>& artist) {
    if (!artist) {
        throw InvalidValueException("artist must not be null");
    }
    if (findArtist(artist->stageName())) {
        throw DuplicateEntryException("artist already in library: " + artist->stageName());
    }
    artists_.push_back(artist);
}

std::shared_ptr<Artist> Library::findArtist(const std::string& stageName) const {
    for (const auto& artist : artists_) {
        if (artist->isKnownAs(stageName)) {
            return artist;
        }
    }
    return nullptr;
}

int Library::trackCount() const { return static_cast<int>(tracks_.size()); }

int Library::totalDurationSeconds() const {
    return std::accumulate(tracks_.begin(), tracks_.end(), 0, [](int total, const std::shared_ptr<Track>& track) {
        return total + track->durationSeconds();
    });
}

void Library::changeOwner(const std::string& newOwner) {
    requireNonEmpty(newOwner, "owner");
    ownerName_ = newOwner;
}

int Library::ageIn(int year) const { return year - createdYear_; }

}  // namespace audio

#include "audio/playlist.hpp"

#include <algorithm>
#include <numeric>
#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

Playlist::Playlist(std::string name, std::shared_ptr<Listener> owner)
    : name_(std::move(name)), owner_(std::move(owner)) {
    requireNonEmpty(name_, "playlist name");
}

void Playlist::add(const std::shared_ptr<Track>& track) {
    if (!track) {
        throw InvalidValueException("track must not be null");
    }
    if (contains(track->title())) {
        throw DuplicateEntryException("track already in playlist: " + track->title());
    }
    tracks_.push_back(track);
}

void Playlist::remove(const std::string& trackTitle) {
    auto found = std::find_if(tracks_.begin(), tracks_.end(), [&](const std::shared_ptr<Track>& track) {
        return toLower(track->title()) == toLower(trackTitle);
    });
    if (found == tracks_.end()) {
        throw NotFoundException("track not found: " + trackTitle);
    }
    tracks_.erase(found);
}

void Playlist::moveTrack(int fromIndex, int toIndex) {
    int last = size() - 1;
    if (fromIndex < 0 || fromIndex > last || toIndex < 0 || toIndex > last) {
        throw PlaylistException("track position is out of range");
    }
    auto track = tracks_[fromIndex];
    tracks_.erase(tracks_.begin() + fromIndex);
    tracks_.insert(tracks_.begin() + toIndex, track);
}

void Playlist::rename(const std::string& newName) {
    requireNonEmpty(newName, "playlist name");
    name_ = newName;
}

void Playlist::clear() { tracks_.clear(); }

bool Playlist::contains(const std::string& trackTitle) const {
    return std::any_of(tracks_.begin(), tracks_.end(), [&](const std::shared_ptr<Track>& track) {
        return toLower(track->title()) == toLower(trackTitle);
    });
}

int Playlist::size() const { return static_cast<int>(tracks_.size()); }

int Playlist::totalDurationSeconds() const {
    return std::accumulate(tracks_.begin(), tracks_.end(), 0, [](int total, const std::shared_ptr<Track>& track) {
        return total + track->durationSeconds();
    });
}

void Playlist::updateDescription(const std::string& text) { description_ = text; }

void Playlist::share() { shared_ = true; }

void Playlist::unshare() { shared_ = false; }

}  // namespace audio

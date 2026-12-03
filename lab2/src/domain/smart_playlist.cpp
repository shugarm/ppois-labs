#include "audio/smart_playlist.hpp"

#include <utility>

#include "audio/validation.hpp"

namespace audio {

SmartPlaylist::SmartPlaylist(std::string name, std::shared_ptr<Listener> owner, std::string genreFilter,
                             int maxDurationSeconds)
    : Playlist(std::move(name), std::move(owner)),
      genreFilter_(std::move(genreFilter)),
      maxDurationSeconds_(maxDurationSeconds) {
    requireNonEmpty(genreFilter_, "genre filter");
    requirePositive(maxDurationSeconds_, "max duration");
}

bool SmartPlaylist::accepts(const Track& track) const {
    bool genreMatches = track.genre() && track.genre()->matches(genreFilter_);
    return genreMatches && track.durationSeconds() <= maxDurationSeconds_;
}

bool SmartPlaylist::tryAdd(const std::shared_ptr<Track>& track) {
    if (!track || !accepts(*track) || contains(track->title())) {
        return false;
    }
    add(track);
    return true;
}

void SmartPlaylist::changeFilter(const std::string& genre, int maxDuration) {
    requireNonEmpty(genre, "genre filter");
    requirePositive(maxDuration, "max duration");
    genreFilter_ = genre;
    maxDurationSeconds_ = maxDuration;
}

void SmartPlaylist::toggleAutoRefresh() { autoRefresh_ = !autoRefresh_; }

void SmartPlaylist::setTrackLimit(int limit) {
    requirePositive(limit, "track limit");
    trackLimit_ = limit;
}

}  // namespace audio

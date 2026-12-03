#include "audio/play_history.hpp"

#include <algorithm>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

PlayHistory::PlayHistory(int capacity) : capacity_(capacity) { requirePositive(capacity_, "history capacity"); }

void PlayHistory::record(const std::shared_ptr<Track>& track) {
    if (!track) {
        throw InvalidValueException("track must not be null");
    }
    if (size() == capacity_) {
        entries_.pop_front();
    }
    entries_.push_back(track);
}

std::shared_ptr<Track> PlayHistory::last() const {
    if (entries_.empty()) {
        throw EmptyCollectionException("play history is empty");
    }
    return entries_.back();
}

int PlayHistory::countOf(const std::string& trackTitle) const {
    return static_cast<int>(std::count_if(entries_.begin(), entries_.end(), [&](const std::shared_ptr<Track>& track) {
        return toLower(track->title()) == toLower(trackTitle);
    }));
}

int PlayHistory::size() const { return static_cast<int>(entries_.size()); }

void PlayHistory::clear() { entries_.clear(); }

}  // namespace audio

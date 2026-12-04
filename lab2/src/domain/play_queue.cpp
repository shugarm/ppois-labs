#include "audio/play_queue.hpp"

#include "audio/exceptions.hpp"

namespace audio {

void PlayQueue::enqueue(const std::shared_ptr<Track>& track) {
    if (!track) {
        throw InvalidValueException("track must not be null");
    }
    tracks_.push_back(track);
}

std::shared_ptr<Track> PlayQueue::current() const {
    if (isEmpty()) {
        throw EmptyCollectionException("play queue is empty");
    }
    return tracks_[currentIndex_];
}

std::shared_ptr<Track> PlayQueue::next() {
    if (isEmpty()) {
        throw EmptyCollectionException("play queue is empty");
    }
    if (currentIndex_ + 1 < static_cast<int>(tracks_.size())) {
        ++currentIndex_;
    } else if (repeat_) {
        currentIndex_ = 0;
    } else {
        throw PlaybackException("end of queue reached");
    }
    return tracks_[currentIndex_];
}

std::shared_ptr<Track> PlayQueue::previous() {
    if (currentIndex_ == 0) {
        throw PlaybackException("already at the first track");
    }
    --currentIndex_;
    return tracks_[currentIndex_];
}

void PlayQueue::setRepeat(bool enabled) { repeat_ = enabled; }

void PlayQueue::clear() {
    tracks_.clear();
    currentIndex_ = 0;
}

int PlayQueue::remaining() const {
    if (isEmpty()) {
        return 0;
    }
    return static_cast<int>(tracks_.size()) - currentIndex_ - 1;
}

bool PlayQueue::isEmpty() const { return tracks_.empty(); }

}  // namespace audio

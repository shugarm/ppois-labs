#pragma once

#include <memory>
#include <vector>

#include "audio/track.hpp"

namespace audio {

class PlayQueue {
public:
    PlayQueue() = default;

    const std::vector<std::shared_ptr<Track>>& tracks() const { return tracks_; }
    int currentIndex() const { return currentIndex_; }
    bool repeat() const { return repeat_; }

    void enqueue(const std::shared_ptr<Track>& track);
    std::shared_ptr<Track> current() const;
    std::shared_ptr<Track> next();
    std::shared_ptr<Track> previous();
    void setRepeat(bool enabled);
    void clear();
    int remaining() const;
    bool isEmpty() const;

private:
    std::vector<std::shared_ptr<Track>> tracks_;
    int currentIndex_ = 0;
    bool repeat_ = false;
};

}  // namespace audio

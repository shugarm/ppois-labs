#pragma once

#include <deque>
#include <memory>
#include <string>

#include "audio/track.hpp"

namespace audio {

class PlayHistory {
public:
    explicit PlayHistory(int capacity);

    int capacity() const { return capacity_; }
    const std::deque<std::shared_ptr<Track>>& entries() const { return entries_; }

    void record(const std::shared_ptr<Track>& track);
    std::shared_ptr<Track> last() const;
    int countOf(const std::string& trackTitle) const;
    int size() const;
    void clear();

private:
    int capacity_;
    std::deque<std::shared_ptr<Track>> entries_;
};

}  // namespace audio

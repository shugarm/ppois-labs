#pragma once

#include <memory>
#include <string>

#include "audio/playlist.hpp"

namespace audio {

class SmartPlaylist : public Playlist {
public:
    SmartPlaylist(std::string name, std::shared_ptr<Listener> owner, std::string genreFilter, int maxDurationSeconds);

    const std::string& genreFilter() const { return genreFilter_; }
    int maxDurationSeconds() const { return maxDurationSeconds_; }

    bool accepts(const Track& track) const;
    bool tryAdd(const std::shared_ptr<Track>& track);
    void changeFilter(const std::string& genre, int maxDuration);

    bool isAutoRefresh() const { return autoRefresh_; }
    int trackLimit() const { return trackLimit_; }
    void toggleAutoRefresh();
    void setTrackLimit(int limit);

private:
    bool autoRefresh_ = false;
    int trackLimit_ = 0;
    std::string genreFilter_;
    int maxDurationSeconds_;
};

}  // namespace audio

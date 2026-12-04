#pragma once

#include <memory>
#include <string>
#include <vector>

#include "audio/listener.hpp"
#include "audio/track.hpp"

namespace audio {

class Playlist {
public:
    Playlist(std::string name, std::shared_ptr<Listener> owner);
    virtual ~Playlist() = default;

    const std::string& name() const { return name_; }
    const std::shared_ptr<Listener>& owner() const { return owner_; }
    const std::vector<std::shared_ptr<Track>>& tracks() const { return tracks_; }

    void add(const std::shared_ptr<Track>& track);
    void remove(const std::string& trackTitle);
    void moveTrack(int fromIndex, int toIndex);
    void rename(const std::string& newName);
    void clear();
    bool contains(const std::string& trackTitle) const;
    int size() const;
    int totalDurationSeconds() const;

    const std::string& description() const { return description_; }
    bool isShared() const { return shared_; }
    void updateDescription(const std::string& text);
    void share();
    void unshare();

private:
    std::string description_ = "";
    bool shared_ = false;
    std::string name_;
    std::shared_ptr<Listener> owner_;
    std::vector<std::shared_ptr<Track>> tracks_;
};

}  // namespace audio

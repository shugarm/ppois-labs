#pragma once

#include <memory>
#include <string>
#include <vector>

#include "audio/track.hpp"

namespace audio {

class Tag {
public:
    explicit Tag(std::string label);

    const std::string& label() const { return label_; }
    const std::vector<std::shared_ptr<Track>>& tracks() const { return tracks_; }

    void attach(const std::shared_ptr<Track>& track);
    void detach(const std::string& trackTitle);
    bool isAttached(const std::string& trackTitle) const;
    int usageCount() const;
    bool isPopular() const;

    const std::string& color() const { return color_; }
    bool isPinned() const { return pinned_; }
    void recolor(const std::string& newColor);
    void pin();

private:
    std::string color_ = "gray";
    bool pinned_ = false;
    std::string label_;
    std::vector<std::shared_ptr<Track>> tracks_;
};

}  // namespace audio

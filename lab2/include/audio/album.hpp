#pragma once

#include <memory>
#include <string>
#include <vector>

#include "audio/artist.hpp"
#include "audio/track.hpp"

namespace audio {

class Album {
public:
    Album(std::string title, int year, std::shared_ptr<Artist> artist);

    const std::string& title() const { return title_; }
    int year() const { return year_; }
    const std::shared_ptr<Artist>& artist() const { return artist_; }
    const std::vector<std::shared_ptr<Track>>& tracks() const { return tracks_; }

    void addTrack(const std::shared_ptr<Track>& track);
    void removeTrack(const std::string& trackTitle);
    std::shared_ptr<Track> findTrack(const std::string& trackTitle) const;
    int trackCount() const;
    int totalDurationSeconds() const;
    bool isLongPlay() const;

    const std::string& label() const { return label_; }
    bool isCompilation() const { return compilation_; }
    void changeLabel(const std::string& newLabel);
    void markCompilation();

private:
    std::string label_ = "";
    bool compilation_ = false;
    std::string title_;
    int year_;
    std::shared_ptr<Artist> artist_;
    std::vector<std::shared_ptr<Track>> tracks_;
};

}  // namespace audio

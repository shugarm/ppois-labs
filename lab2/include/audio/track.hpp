#pragma once

#include <memory>
#include <string>

#include "audio/artist.hpp"
#include "audio/audio_format.hpp"
#include "audio/genre.hpp"

namespace audio {

struct TrackInfo {
    std::string title;
    int durationSeconds = 0;
    int bitrateKbps = 0;
    std::shared_ptr<AudioFormat> format;
    std::shared_ptr<Genre> genre;
    std::shared_ptr<Artist> artist;
};

class Track {
public:
    explicit Track(TrackInfo info);
    virtual ~Track() = default;

    const std::string& title() const { return info_.title; }
    int durationSeconds() const { return info_.durationSeconds; }
    int bitrateKbps() const { return info_.bitrateKbps; }
    const std::shared_ptr<AudioFormat>& format() const { return info_.format; }
    const std::shared_ptr<Genre>& genre() const { return info_.genre; }
    const std::shared_ptr<Artist>& artist() const { return info_.artist; }
    int playCount() const { return playCount_; }

    void play();
    void rename(const std::string& newTitle);
    void changeGenre(const std::shared_ptr<Genre>& newGenre);
    bool isLong() const;
    bool isBy(const std::string& artistName) const;
    double sizeMb() const;
    std::string formattedDuration() const;
    virtual std::string kind() const;

    int releaseYear() const { return releaseYear_; }
    bool isFavorite() const { return favorite_; }
    void setReleaseYear(int year);
    void toggleFavorite();

private:
    int releaseYear_ = 0;
    bool favorite_ = false;
    TrackInfo info_;
    int playCount_ = 0;
};

}  // namespace audio

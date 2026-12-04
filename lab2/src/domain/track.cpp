#include "audio/track.hpp"

#include <utility>

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

namespace {

void validateInfo(const TrackInfo& info) {
    requireNonEmpty(info.title, "track title");
    if (info.durationSeconds <= 0) {
        throw InvalidDurationException("duration must be positive");
    }
    if (!info.format || !info.format->supportsBitrate(info.bitrateKbps)) {
        throw InvalidFormatException("format does not support bitrate");
    }
}

}  // namespace

Track::Track(TrackInfo info) : info_(std::move(info)) { validateInfo(info_); }

void Track::play() { ++playCount_; }

void Track::rename(const std::string& newTitle) {
    requireNonEmpty(newTitle, "track title");
    info_.title = newTitle;
}

void Track::changeGenre(const std::shared_ptr<Genre>& newGenre) { info_.genre = newGenre; }

bool Track::isLong() const { return info_.durationSeconds >= limits::kLongTrackSeconds; }

bool Track::isBy(const std::string& artistName) const { return info_.artist && info_.artist->isKnownAs(artistName); }

double Track::sizeMb() const { return info_.format->estimateSizeMb(info_.durationSeconds, info_.bitrateKbps); }

std::string Track::formattedDuration() const {
    int minutes = info_.durationSeconds / limits::kSecondsPerMinute;
    int seconds = info_.durationSeconds % limits::kSecondsPerMinute;
    std::string padding = seconds < 10 ? "0" : "";
    return std::to_string(minutes) + ":" + padding + std::to_string(seconds);
}

std::string Track::kind() const { return "track"; }

void Track::setReleaseYear(int year) {
    requirePositive(year, "release year");
    releaseYear_ = year;
}

void Track::toggleFavorite() { favorite_ = !favorite_; }

}  // namespace audio

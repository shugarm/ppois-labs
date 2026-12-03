#include "audio/song.hpp"

#include <utility>

#include "audio/exceptions.hpp"

namespace audio {

Song::Song(TrackInfo info, bool explicitContent) : Track(std::move(info)), explicit_(explicitContent) {}

void Song::attachLyrics(const std::shared_ptr<Lyrics>& newLyrics) {
    if (!newLyrics) {
        throw InvalidValueException("lyrics must not be null");
    }
    lyrics_ = newLyrics;
}

bool Song::hasLyrics() const { return lyrics_ != nullptr; }

void Song::markExplicit() { explicit_ = true; }

std::string Song::kind() const { return "song"; }

}  // namespace audio

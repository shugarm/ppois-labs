#pragma once

#include <memory>

#include "audio/lyrics.hpp"
#include "audio/track.hpp"

namespace audio {

class Song : public Track {
public:
    explicit Song(TrackInfo info, bool explicitContent = false);

    bool isExplicit() const { return explicit_; }
    const std::shared_ptr<Lyrics>& lyrics() const { return lyrics_; }

    void attachLyrics(const std::shared_ptr<Lyrics>& newLyrics);
    bool hasLyrics() const;
    void markExplicit();
    std::string kind() const override;

private:
    bool explicit_;
    std::shared_ptr<Lyrics> lyrics_;
};

}  // namespace audio

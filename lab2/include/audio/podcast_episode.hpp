#pragma once

#include <string>

#include "audio/track.hpp"

namespace audio {

class PodcastEpisode : public Track {
public:
    PodcastEpisode(TrackInfo info, std::string showName, std::string host, int episodeNumber);

    const std::string& showName() const { return showName_; }
    const std::string& host() const { return host_; }
    int episodeNumber() const { return episodeNumber_; }

    bool isPremiere() const;
    int nextEpisodeNumber() const;
    std::string kind() const override;

    int publishedYear() const { return publishedYear_; }
    bool isTranscriptAvailable() const { return transcriptAvailable_; }
    void publish(int year);
    void attachTranscript();

private:
    int publishedYear_ = 0;
    bool transcriptAvailable_ = false;
    std::string showName_;
    std::string host_;
    int episodeNumber_;
};

}  // namespace audio

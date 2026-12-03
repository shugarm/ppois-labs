#include "audio/podcast_episode.hpp"

#include <utility>

#include "audio/validation.hpp"

namespace audio {

PodcastEpisode::PodcastEpisode(TrackInfo info, std::string showName, std::string host, int episodeNumber)
    : Track(std::move(info)), showName_(std::move(showName)), host_(std::move(host)), episodeNumber_(episodeNumber) {
    requireNonEmpty(showName_, "show name");
    requireNonEmpty(host_, "host");
    requirePositive(episodeNumber_, "episode number");
}

bool PodcastEpisode::isPremiere() const { return episodeNumber_ == 1; }

int PodcastEpisode::nextEpisodeNumber() const { return episodeNumber_ + 1; }

std::string PodcastEpisode::kind() const { return "podcast"; }

void PodcastEpisode::publish(int year) {
    requirePositive(year, "year");
    publishedYear_ = year;
}

void PodcastEpisode::attachTranscript() { transcriptAvailable_ = true; }

}  // namespace audio

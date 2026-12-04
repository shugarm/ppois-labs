#include "audio/audio_player.hpp"

#include <algorithm>
#include <utility>

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

AudioPlayer::AudioPlayer(std::string name) : name_(std::move(name)), volume_(limits::kInitialVolume) {
    requireNonEmpty(name_, "player name");
}

std::shared_ptr<Track> AudioPlayer::play() {
    if (queue_.isEmpty()) {
        throw PlaybackException("nothing to play");
    }
    auto track = queue_.current();
    track->play();
    state_ = PlayerState::Playing;
    return track;
}

void AudioPlayer::pause() {
    if (state_ != PlayerState::Playing) {
        throw PlaybackException("player is not playing");
    }
    state_ = PlayerState::Paused;
}

void AudioPlayer::stop() { state_ = PlayerState::Stopped; }

void AudioPlayer::setVolume(int level) {
    requireInRange(level, limits::kMinVolume, limits::kMaxVolume, "volume");
    volume_ = level;
}

void AudioPlayer::volumeUp() { volume_ = std::min(limits::kMaxVolume, volume_ + limits::kVolumeStep); }

void AudioPlayer::volumeDown() { volume_ = std::max(limits::kMinVolume, volume_ - limits::kVolumeStep); }

bool AudioPlayer::isPlaying() const { return state_ == PlayerState::Playing; }

void AudioPlayer::toggleShuffle() { shuffle_ = !shuffle_; }

void AudioPlayer::toggleMute() { muted_ = !muted_; }

}  // namespace audio

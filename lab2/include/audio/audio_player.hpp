#pragma once

#include <memory>
#include <string>

#include "audio/equalizer.hpp"
#include "audio/play_queue.hpp"

namespace audio {

enum class PlayerState { Stopped, Playing, Paused };

class AudioPlayer {
public:
    explicit AudioPlayer(std::string name);

    const std::string& name() const { return name_; }
    int volume() const { return volume_; }
    PlayerState state() const { return state_; }
    Equalizer& equalizer() { return equalizer_; }
    PlayQueue& queue() { return queue_; }

    std::shared_ptr<Track> play();
    void pause();
    void stop();
    void setVolume(int level);
    void volumeUp();
    void volumeDown();
    bool isPlaying() const;

    bool isShuffle() const { return shuffle_; }
    bool isMuted() const { return muted_; }
    void toggleShuffle();
    void toggleMute();

private:
    bool shuffle_ = false;
    bool muted_ = false;
    std::string name_;
    int volume_;
    PlayerState state_ = PlayerState::Stopped;
    Equalizer equalizer_;
    PlayQueue queue_;
};

}  // namespace audio

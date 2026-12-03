#pragma once

#include <memory>
#include <string>

#include "audio/artist.hpp"
#include "audio/audio_format.hpp"
#include "audio/genre.hpp"
#include "audio/listener.hpp"
#include "audio/song.hpp"

namespace fixtures {

inline std::shared_ptr<audio::Artist> artist(const std::string& stageName = "Queen") {
    return std::make_shared<audio::Artist>("Freddie", 1946, "UK", stageName);
}

inline std::shared_ptr<audio::AudioFormat> mp3() { return std::make_shared<audio::AudioFormat>("mp3", false, 320); }

inline std::shared_ptr<audio::Genre> rock() { return std::make_shared<audio::Genre>("Rock", "Loud guitars"); }

inline std::shared_ptr<audio::Listener> listener() {
    return std::make_shared<audio::Listener>("Masha", 2000, "BY", "Rock");
}

inline audio::TrackInfo info(const std::string& title = "Bohemian", int seconds = 300) {
    return audio::TrackInfo{title, seconds, 320, mp3(), rock(), artist()};
}

inline std::shared_ptr<audio::Song> song(const std::string& title = "Bohemian", int seconds = 300) {
    return std::make_shared<audio::Song>(info(title, seconds));
}

}  // namespace fixtures

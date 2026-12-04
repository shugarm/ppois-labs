#include "audio/equalizer.hpp"

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

void Equalizer::setBands(int bass, int mid, int treble) {
    requireInRange(bass, limits::kMinEqualizerLevel, limits::kMaxEqualizerLevel, "bass");
    requireInRange(mid, limits::kMinEqualizerLevel, limits::kMaxEqualizerLevel, "mid");
    requireInRange(treble, limits::kMinEqualizerLevel, limits::kMaxEqualizerLevel, "treble");
    bass_ = bass;
    mid_ = mid;
    treble_ = treble;
    preset_ = "custom";
}

void Equalizer::applyPreset(const std::string& presetName) {
    if (presetName == "flat") {
        reset();
    } else if (presetName == "bass") {
        setBands(limits::kBassPresetLevel, 0, 0);
    } else if (presetName == "rock") {
        setBands(limits::kRockPresetLevel, -1, limits::kRockPresetLevel);
    } else {
        throw NotFoundException("unknown preset: " + presetName);
    }
    preset_ = presetName;
}

void Equalizer::reset() {
    bass_ = 0;
    mid_ = 0;
    treble_ = 0;
    preset_ = "flat";
}

bool Equalizer::isFlat() const { return bass_ == 0 && mid_ == 0 && treble_ == 0; }

void Equalizer::toggle() { enabled_ = !enabled_; }

void Equalizer::setBalance(int value) {
    requireInRange(value, -limits::kMaxBalance, limits::kMaxBalance, "balance");
    balance_ = value;
}

}  // namespace audio

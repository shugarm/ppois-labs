#pragma once

#include <string>

namespace audio {

class Equalizer {
public:
    Equalizer() = default;

    int bass() const { return bass_; }
    int mid() const { return mid_; }
    int treble() const { return treble_; }
    const std::string& preset() const { return preset_; }

    void setBands(int bass, int mid, int treble);
    void applyPreset(const std::string& presetName);
    void reset();
    bool isFlat() const;

    bool isEnabled() const { return enabled_; }
    int balance() const { return balance_; }
    void toggle();
    void setBalance(int value);

private:
    bool enabled_ = true;
    int balance_ = 0;
    int bass_ = 0;
    int mid_ = 0;
    int treble_ = 0;
    std::string preset_ = "flat";
};

}  // namespace audio

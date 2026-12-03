#include "audio/audio_format.hpp"

#include <utility>

#include "audio/constants.hpp"
#include "audio/validation.hpp"

namespace audio {

AudioFormat::AudioFormat(std::string name, bool lossless, int maxBitrateKbps)
    : name_(std::move(name)), lossless_(lossless), maxBitrateKbps_(maxBitrateKbps) {
    requireNonEmpty(name_, "format name");
    requirePositive(maxBitrateKbps_, "max bitrate");
}

bool AudioFormat::supportsBitrate(int bitrateKbps) const { return bitrateKbps > 0 && bitrateKbps <= maxBitrateKbps_; }

double AudioFormat::estimateSizeMb(int durationSeconds, int bitrateKbps) const {
    double kilobytes = static_cast<double>(bitrateKbps) * durationSeconds / limits::kBitsPerByte;
    return kilobytes / limits::kKilobytesPerMegabyte;
}

bool AudioFormat::isCompressed() const { return !lossless_; }

void AudioFormat::changeExtension(const std::string& newExtension) {
    requireNonEmpty(newExtension, "extension");
    extension_ = newExtension;
}

bool AudioFormat::hasExtension(const std::string& candidate) const { return toLower(extension_) == toLower(candidate); }

}  // namespace audio

#pragma once

#include <string>

namespace audio {

class AudioFormat {
public:
    AudioFormat(std::string name, bool lossless, int maxBitrateKbps);

    const std::string& name() const { return name_; }
    bool isLossless() const { return lossless_; }
    int maxBitrateKbps() const { return maxBitrateKbps_; }

    bool supportsBitrate(int bitrateKbps) const;
    double estimateSizeMb(int durationSeconds, int bitrateKbps) const;
    bool isCompressed() const;

    const std::string& extension() const { return extension_; }
    const std::string& container() const { return container_; }
    void changeExtension(const std::string& newExtension);
    bool hasExtension(const std::string& candidate) const;

private:
    std::string extension_ = "";
    std::string container_ = "";
    std::string name_;
    bool lossless_;
    int maxBitrateKbps_;
};

}  // namespace audio

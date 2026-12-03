#pragma once

#include <string>
#include <vector>

namespace audio {

struct TrackRecord {
    std::string title;
    std::string artist;
    std::string genre;
    int durationSeconds = 0;
    int bitrateKbps = 0;
};

class CsvImporter {
public:
    TrackRecord parseLine(const std::string& line) const;
    std::vector<TrackRecord> parseAll(const std::string& text) const;
};

}  // namespace audio

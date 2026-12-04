#include "audio/csv_exporter.hpp"

namespace audio {

std::string CsvExporter::toLine(const Track& track) const {
    std::string artist = track.artist() ? track.artist()->stageName() : "";
    std::string genre = track.genre() ? track.genre()->name() : "";
    return track.title() + kCsvSeparator + artist + kCsvSeparator + genre + kCsvSeparator +
           std::to_string(track.durationSeconds()) + kCsvSeparator + std::to_string(track.bitrateKbps());
}

std::string CsvExporter::exportLibrary(const Library& library) const {
    std::string result;
    for (const auto& track : library.tracks()) {
        result += toLine(*track) + "\n";
    }
    return result;
}

}  // namespace audio

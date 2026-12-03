#include "audio/statistics.hpp"

#include <algorithm>
#include <numeric>

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"

namespace audio {

Statistics::Statistics(const Library& library) : library_(library) {}

int Statistics::totalPlays() const {
    return std::accumulate(library_.tracks().begin(), library_.tracks().end(), 0,
                           [](int total, const std::shared_ptr<Track>& track) { return total + track->playCount(); });
}

double Statistics::averageDurationSeconds() const {
    if (library_.trackCount() == 0) {
        throw EmptyCollectionException("library has no tracks");
    }
    return static_cast<double>(library_.totalDurationSeconds()) / library_.trackCount();
}

std::shared_ptr<Track> Statistics::mostPlayed() const {
    if (library_.trackCount() == 0) {
        throw EmptyCollectionException("library has no tracks");
    }
    return *std::max_element(library_.tracks().begin(), library_.tracks().end(),
                             [](const std::shared_ptr<Track>& left, const std::shared_ptr<Track>& right) {
                                 return left->playCount() < right->playCount();
                             });
}

int Statistics::countByGenre(const std::string& genreName) const {
    return static_cast<int>(std::count_if(
        library_.tracks().begin(), library_.tracks().end(),
        [&](const std::shared_ptr<Track>& track) { return track->genre() && track->genre()->matches(genreName); }));
}

int Statistics::totalMinutes() const { return library_.totalDurationSeconds() / limits::kSecondsPerMinute; }

}  // namespace audio

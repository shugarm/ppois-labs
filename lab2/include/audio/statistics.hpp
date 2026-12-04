#pragma once

#include <memory>
#include <string>

#include "audio/library.hpp"

namespace audio {

class Statistics {
public:
    explicit Statistics(const Library& library);

    int totalPlays() const;
    double averageDurationSeconds() const;
    std::shared_ptr<Track> mostPlayed() const;
    int countByGenre(const std::string& genreName) const;
    int totalMinutes() const;

private:
    const Library& library_;
};

}  // namespace audio

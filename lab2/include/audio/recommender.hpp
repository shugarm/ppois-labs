#pragma once

#include <memory>
#include <string>
#include <vector>

#include "audio/library.hpp"

namespace audio {

class Recommender {
public:
    explicit Recommender(const Library& library);

    std::vector<std::shared_ptr<Track>> byGenre(const std::string& genreName, int limit) const;
    std::vector<std::shared_ptr<Track>> similarTo(const Track& track, int limit) const;
    std::vector<std::shared_ptr<Track>> topPlayed(int limit) const;

private:
    const Library& library_;
};

}  // namespace audio

#pragma once

#include <memory>
#include <string>
#include <vector>

#include "audio/library.hpp"

namespace audio {

class SearchEngine {
public:
    explicit SearchEngine(const Library& library);

    std::vector<std::shared_ptr<Track>> byTitle(const std::string& part) const;
    std::vector<std::shared_ptr<Track>> byArtist(const std::string& artistName) const;
    std::vector<std::shared_ptr<Track>> byGenre(const std::string& genreName) const;
    std::vector<std::shared_ptr<Track>> longerThan(int seconds) const;
    std::vector<std::shared_ptr<Track>> sortedByDuration() const;

private:
    const Library& library_;
};

}  // namespace audio

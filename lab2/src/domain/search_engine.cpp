#include "audio/search_engine.hpp"

#include <algorithm>

#include "audio/validation.hpp"

namespace audio {

SearchEngine::SearchEngine(const Library& library) : library_(library) {}

std::vector<std::shared_ptr<Track>> SearchEngine::byTitle(const std::string& part) const {
    std::vector<std::shared_ptr<Track>> result;
    for (const auto& track : library_.tracks()) {
        if (containsIgnoreCase(track->title(), part)) {
            result.push_back(track);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Track>> SearchEngine::byArtist(const std::string& artistName) const {
    std::vector<std::shared_ptr<Track>> result;
    for (const auto& track : library_.tracks()) {
        if (track->isBy(artistName)) {
            result.push_back(track);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Track>> SearchEngine::byGenre(const std::string& genreName) const {
    std::vector<std::shared_ptr<Track>> result;
    for (const auto& track : library_.tracks()) {
        if (track->genre() && track->genre()->matches(genreName)) {
            result.push_back(track);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Track>> SearchEngine::longerThan(int seconds) const {
    std::vector<std::shared_ptr<Track>> result;
    for (const auto& track : library_.tracks()) {
        if (track->durationSeconds() > seconds) {
            result.push_back(track);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Track>> SearchEngine::sortedByDuration() const {
    auto result = library_.tracks();
    std::sort(result.begin(), result.end(),
              [](const std::shared_ptr<Track>& left, const std::shared_ptr<Track>& right) {
                  return left->durationSeconds() < right->durationSeconds();
              });
    return result;
}

}  // namespace audio

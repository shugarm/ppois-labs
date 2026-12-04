#include "audio/recommender.hpp"

#include <algorithm>

#include "audio/validation.hpp"

namespace audio {

namespace {

std::vector<std::shared_ptr<Track>> limited(std::vector<std::shared_ptr<Track>> tracks, int limit) {
    requirePositive(limit, "limit");
    if (static_cast<int>(tracks.size()) > limit) {
        tracks.resize(limit);
    }
    return tracks;
}

bool isSimilar(const Track& candidate, const Track& reference) {
    bool sameGenre = candidate.genre() && reference.genre() && candidate.genre()->matches(reference.genre()->name());
    return sameGenre && candidate.title() != reference.title();
}

}  // namespace

Recommender::Recommender(const Library& library) : library_(library) {}

std::vector<std::shared_ptr<Track>> Recommender::byGenre(const std::string& genreName, int limit) const {
    std::vector<std::shared_ptr<Track>> matching;
    for (const auto& track : library_.tracks()) {
        if (track->genre() && track->genre()->matches(genreName)) {
            matching.push_back(track);
        }
    }
    return limited(matching, limit);
}

std::vector<std::shared_ptr<Track>> Recommender::similarTo(const Track& track, int limit) const {
    std::vector<std::shared_ptr<Track>> matching;
    for (const auto& candidate : library_.tracks()) {
        if (isSimilar(*candidate, track)) {
            matching.push_back(candidate);
        }
    }
    return limited(matching, limit);
}

std::vector<std::shared_ptr<Track>> Recommender::topPlayed(int limit) const {
    auto sorted = library_.tracks();
    std::stable_sort(sorted.begin(), sorted.end(),
                     [](const std::shared_ptr<Track>& left, const std::shared_ptr<Track>& right) {
                         return left->playCount() > right->playCount();
                     });
    return limited(sorted, limit);
}

}  // namespace audio

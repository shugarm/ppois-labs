#include "audio/collection_system.hpp"

#include <sstream>

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"
#include "audio/song.hpp"
#include "audio/validation.hpp"

namespace audio {

namespace {

constexpr int kDefaultBirthYear = 1990;
constexpr int kGenrePlayPoints = 1;
constexpr int kLosslessBitrate = 1411;
constexpr int kMp3Bitrate = 320;
constexpr int kAacBitrate = 256;
constexpr const char* kDefaultCountry = "Unknown";
constexpr const char* kDefaultOwner = "Guest";
constexpr const char* kDefaultDescription = "Auto-registered genre";

template <typename Value>
std::shared_ptr<Value> lookup(const std::map<std::string, std::shared_ptr<Value>>& registry, const std::string& name,
                              const std::string& kind) {
    auto found = registry.find(toLower(name));
    if (found == registry.end()) {
        throw NotFoundException(kind + " not found: " + name);
    }
    return found->second;
}

}  // namespace

CollectionSystem::CollectionSystem()
    : library_("My audio collection"),
      player_("Main player"),
      history_(limits::kHistoryCapacity),
      owner_(std::make_shared<Listener>(kDefaultOwner, kDefaultBirthYear, kDefaultCountry, "Any")) {
    registerDefaultFormats();
}

void CollectionSystem::registerDefaultFormats() {
    formats_["mp3"] = std::make_shared<AudioFormat>("mp3", false, kMp3Bitrate);
    formats_["aac"] = std::make_shared<AudioFormat>("aac", false, kAacBitrate);
    formats_["flac"] = std::make_shared<AudioFormat>("flac", true, kLosslessBitrate);
    formats_["wav"] = std::make_shared<AudioFormat>("wav", true, kLosslessBitrate);
}

std::shared_ptr<Genre> CollectionSystem::registerGenre(const std::string& name, const std::string& description) {
    auto genre = std::make_shared<Genre>(name, description);
    if (!genres_.emplace(toLower(name), genre).second) {
        throw DuplicateEntryException("genre already registered: " + name);
    }
    return genre;
}

std::shared_ptr<Genre> CollectionSystem::findGenre(const std::string& name) const {
    return lookup(genres_, name, "genre");
}

std::shared_ptr<AudioFormat> CollectionSystem::findFormat(const std::string& name) const {
    return lookup(formats_, name, "format");
}

std::shared_ptr<Genre> CollectionSystem::genreOrRegister(const std::string& name) {
    auto found = genres_.find(toLower(name));
    return found != genres_.end() ? found->second : registerGenre(name, kDefaultDescription);
}

std::shared_ptr<Artist> CollectionSystem::registerArtist(const std::string& stageName) {
    auto artist = std::make_shared<Artist>(stageName, kDefaultBirthYear, kDefaultCountry, stageName);
    library_.addArtist(artist);
    return artist;
}

std::shared_ptr<Artist> CollectionSystem::artistOrRegister(const std::string& stageName) {
    auto existing = library_.findArtist(stageName);
    return existing ? existing : registerArtist(stageName);
}

std::shared_ptr<Track> CollectionSystem::addTrack(const TrackRecord& record, const std::string& formatName) {
    TrackInfo info{record.title,           record.durationSeconds,        record.bitrateKbps,
                   findFormat(formatName), genreOrRegister(record.genre), artistOrRegister(record.artist)};
    auto song = std::make_shared<Song>(info);
    library_.addTrack(song);
    return song;
}

void CollectionSystem::removeTrack(const std::string& title) { library_.removeTrack(title); }

int CollectionSystem::importCsv(const std::string& text) {
    auto records = CsvImporter().parseAll(text);
    for (const auto& record : records) {
        addTrack(record, "mp3");
    }
    return static_cast<int>(records.size());
}

std::string CollectionSystem::exportCsv() const { return CsvExporter().exportLibrary(library_); }

std::shared_ptr<Playlist> CollectionSystem::createPlaylist(const std::string& name) {
    auto playlist = std::make_shared<Playlist>(name, owner_);
    if (!playlists_.emplace(toLower(name), playlist).second) {
        throw DuplicateEntryException("playlist already exists: " + name);
    }
    return playlist;
}

std::shared_ptr<Playlist> CollectionSystem::findPlaylist(const std::string& name) const {
    return lookup(playlists_, name, "playlist");
}

void CollectionSystem::addToPlaylist(const std::string& playlistName, const std::string& trackTitle) {
    auto playlist = findPlaylist(playlistName);
    auto track = library_.findTrack(trackTitle);
    if (!track) {
        throw NotFoundException("track not found: " + trackTitle);
    }
    playlist->add(track);
}

std::vector<std::string> CollectionSystem::playlistNames() const {
    std::vector<std::string> names;
    for (const auto& entry : playlists_) {
        names.push_back(entry.second->name());
    }
    return names;
}

std::shared_ptr<Track> CollectionSystem::playTrack(const std::string& title) {
    auto track = library_.findTrack(title);
    if (!track) {
        throw NotFoundException("track not found: " + title);
    }
    player_.queue().clear();
    player_.queue().enqueue(track);
    player_.play();
    history_.record(track);
    track->genre()->increasePopularity(kGenrePlayPoints);
    return track;
}

std::vector<std::shared_ptr<Track>> CollectionSystem::search(const std::string& part) const {
    return SearchEngine(library_).byTitle(part);
}

std::vector<std::shared_ptr<Track>> CollectionSystem::recommend(const std::string& genreName) const {
    return Recommender(library_).byGenre(genreName, limits::kDefaultRecommendations);
}

std::string CollectionSystem::report() const {
    Statistics statistics(library_);
    std::ostringstream out;
    out << "Tracks: " << library_.trackCount() << "\n";
    out << "Total minutes: " << statistics.totalMinutes() << "\n";
    out << "Total plays: " << statistics.totalPlays() << "\n";
    out << "Playlists: " << playlists_.size() << "\n";
    return out.str();
}

}  // namespace audio

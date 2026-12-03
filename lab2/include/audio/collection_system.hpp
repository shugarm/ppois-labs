#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "audio/audio_player.hpp"
#include "audio/csv_exporter.hpp"
#include "audio/csv_importer.hpp"
#include "audio/library.hpp"
#include "audio/play_history.hpp"
#include "audio/playlist.hpp"
#include "audio/recommender.hpp"
#include "audio/search_engine.hpp"
#include "audio/statistics.hpp"

namespace audio {

class CollectionSystem {
public:
    CollectionSystem();

    const Library& library() const { return library_; }
    AudioPlayer& player() { return player_; }
    const PlayHistory& history() const { return history_; }

    std::shared_ptr<Genre> registerGenre(const std::string& name, const std::string& description);
    std::shared_ptr<Genre> findGenre(const std::string& name) const;
    std::shared_ptr<AudioFormat> findFormat(const std::string& name) const;
    std::shared_ptr<Artist> registerArtist(const std::string& stageName);
    std::shared_ptr<Track> addTrack(const TrackRecord& record, const std::string& formatName);
    void removeTrack(const std::string& title);
    int importCsv(const std::string& text);
    std::string exportCsv() const;

    std::shared_ptr<Playlist> createPlaylist(const std::string& name);
    std::shared_ptr<Playlist> findPlaylist(const std::string& name) const;
    void addToPlaylist(const std::string& playlistName, const std::string& trackTitle);
    std::vector<std::string> playlistNames() const;

    std::shared_ptr<Track> playTrack(const std::string& title);
    std::vector<std::shared_ptr<Track>> search(const std::string& part) const;
    std::vector<std::shared_ptr<Track>> recommend(const std::string& genreName) const;
    std::string report() const;

private:
    void registerDefaultFormats();
    std::shared_ptr<Genre> genreOrRegister(const std::string& name);
    std::shared_ptr<Artist> artistOrRegister(const std::string& stageName);

    Library library_;
    AudioPlayer player_;
    PlayHistory history_;
    std::shared_ptr<Listener> owner_;
    std::map<std::string, std::shared_ptr<Genre>> genres_;
    std::map<std::string, std::shared_ptr<AudioFormat>> formats_;
    std::map<std::string, std::shared_ptr<Playlist>> playlists_;
};

}  // namespace audio

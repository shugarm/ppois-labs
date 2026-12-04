#pragma once

#include <memory>
#include <string>
#include <vector>

#include "audio/album.hpp"
#include "audio/track.hpp"

namespace audio {

class Library {
public:
    explicit Library(std::string name);

    const std::string& name() const { return name_; }
    const std::vector<std::shared_ptr<Track>>& tracks() const { return tracks_; }
    const std::vector<std::shared_ptr<Album>>& albums() const { return albums_; }
    const std::vector<std::shared_ptr<Artist>>& artists() const { return artists_; }

    void addTrack(const std::shared_ptr<Track>& track);
    void removeTrack(const std::string& title);
    std::shared_ptr<Track> findTrack(const std::string& title) const;
    void addAlbum(const std::shared_ptr<Album>& album);
    void addArtist(const std::shared_ptr<Artist>& artist);
    std::shared_ptr<Artist> findArtist(const std::string& stageName) const;
    int trackCount() const;
    int totalDurationSeconds() const;

    const std::string& ownerName() const { return ownerName_; }
    int createdYear() const { return createdYear_; }
    void changeOwner(const std::string& newOwner);
    int ageIn(int year) const;

private:
    std::string ownerName_ = "";
    int createdYear_ = 0;
    std::string name_;
    std::vector<std::shared_ptr<Track>> tracks_;
    std::vector<std::shared_ptr<Album>> albums_;
    std::vector<std::shared_ptr<Artist>> artists_;
};

}  // namespace audio

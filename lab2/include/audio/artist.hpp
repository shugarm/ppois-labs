#pragma once

#include <string>

#include "audio/person.hpp"

namespace audio {

class Artist : public Person {
public:
    Artist(const std::string& name, int birthYear, const std::string& country, std::string stageName);

    const std::string& stageName() const { return stageName_; }
    int albumsReleased() const { return albumsReleased_; }

    void releaseAlbum();
    void changeStageName(const std::string& newName);
    bool isKnownAs(const std::string& title) const;
    std::string describe() const override;

    const std::string& biography() const { return biography_; }
    int monthlyListeners() const { return monthlyListeners_; }
    void updateBiography(const std::string& text);
    void addListeners(int count);

private:
    std::string biography_ = "";
    int monthlyListeners_ = 0;
    std::string stageName_;
    int albumsReleased_ = 0;
};

}  // namespace audio

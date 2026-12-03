#pragma once

#include <string>

#include "audio/person.hpp"

namespace audio {

class Listener : public Person {
public:
    Listener(const std::string& name, int birthYear, const std::string& country, std::string favoriteGenre);

    const std::string& favoriteGenre() const { return favoriteGenre_; }
    int listenedMinutes() const { return listenedMinutes_; }

    void addListening(int minutes);
    void changeFavoriteGenre(const std::string& genreName);
    bool isHeavyListener() const;

    const std::string& email() const { return email_; }
    bool isPremium() const { return premium_; }
    void changeEmail(const std::string& newEmail);
    void upgradeToPremium();

private:
    std::string email_ = "";
    bool premium_ = false;
    std::string favoriteGenre_;
    int listenedMinutes_ = 0;
};

}  // namespace audio

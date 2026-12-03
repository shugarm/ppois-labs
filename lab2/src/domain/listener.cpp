#include "audio/listener.hpp"

#include <utility>

#include "audio/constants.hpp"
#include "audio/validation.hpp"

namespace audio {

Listener::Listener(const std::string& name, int birthYear, const std::string& country, std::string favoriteGenre)
    : Person(name, birthYear, country), favoriteGenre_(std::move(favoriteGenre)) {}

void Listener::addListening(int minutes) {
    requirePositive(minutes, "minutes");
    listenedMinutes_ += minutes;
}

void Listener::changeFavoriteGenre(const std::string& genreName) {
    requireNonEmpty(genreName, "genre");
    favoriteGenre_ = genreName;
}

bool Listener::isHeavyListener() const { return listenedMinutes_ >= limits::kHeavyListenerMinutes; }

void Listener::changeEmail(const std::string& newEmail) {
    requireNonEmpty(newEmail, "email");
    email_ = newEmail;
}

void Listener::upgradeToPremium() { premium_ = true; }

}  // namespace audio

#include "audio/lyrics.hpp"

#include <sstream>
#include <utility>

#include "audio/validation.hpp"

namespace audio {

Lyrics::Lyrics(std::string text, std::string language) : text_(std::move(text)), language_(std::move(language)) {
    requireNonEmpty(text_, "lyrics text");
    requireNonEmpty(language_, "language");
}

int Lyrics::wordCount() const {
    std::istringstream stream(text_);
    std::string word;
    int count = 0;
    while (stream >> word) {
        ++count;
    }
    return count;
}

bool Lyrics::contains(const std::string& word) const { return containsIgnoreCase(text_, word); }

bool Lyrics::isInLanguage(const std::string& language) const { return toLower(language_) == toLower(language); }

void Lyrics::setAuthor(const std::string& name) { author_ = name; }

void Lyrics::markTranslated() { translated_ = true; }

}  // namespace audio

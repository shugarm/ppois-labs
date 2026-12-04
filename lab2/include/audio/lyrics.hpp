#pragma once

#include <string>

namespace audio {

class Lyrics {
public:
    Lyrics(std::string text, std::string language);

    const std::string& text() const { return text_; }
    const std::string& language() const { return language_; }

    int wordCount() const;
    bool contains(const std::string& word) const;
    bool isInLanguage(const std::string& language) const;

    const std::string& author() const { return author_; }
    bool isTranslated() const { return translated_; }
    void setAuthor(const std::string& name);
    void markTranslated();

private:
    std::string author_ = "";
    bool translated_ = false;
    std::string text_;
    std::string language_;
};

}  // namespace audio

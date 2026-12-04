#include "audio/audio_book.hpp"

#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

namespace {
constexpr double kPercent = 100.0;
}

AudioBook::AudioBook(TrackInfo info, std::string narrator, int chapterCount)
    : Track(std::move(info)), narrator_(std::move(narrator)), chapterCount_(chapterCount) {
    requireNonEmpty(narrator_, "narrator");
    requirePositive(chapterCount_, "chapter count");
}

void AudioBook::advanceChapter() {
    if (isFinished()) {
        throw PlaybackException("audio book is already finished");
    }
    ++currentChapter_;
}

bool AudioBook::isFinished() const { return currentChapter_ >= chapterCount_; }

double AudioBook::progressPercent() const { return kPercent * currentChapter_ / chapterCount_; }

std::string AudioBook::kind() const { return "audiobook"; }

void AudioBook::changePublisher(const std::string& name) { publisher_ = name; }

void AudioBook::markAbridged() { abridged_ = true; }

}  // namespace audio

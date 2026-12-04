#pragma once

#include <string>

#include "audio/track.hpp"

namespace audio {

class AudioBook : public Track {
public:
    AudioBook(TrackInfo info, std::string narrator, int chapterCount);

    const std::string& narrator() const { return narrator_; }
    int chapterCount() const { return chapterCount_; }
    int currentChapter() const { return currentChapter_; }

    void advanceChapter();
    bool isFinished() const;
    double progressPercent() const;
    std::string kind() const override;

    const std::string& publisher() const { return publisher_; }
    bool isAbridged() const { return abridged_; }
    void changePublisher(const std::string& name);
    void markAbridged();

private:
    std::string publisher_ = "";
    bool abridged_ = false;
    std::string narrator_;
    int chapterCount_;
    int currentChapter_ = 1;
};

}  // namespace audio

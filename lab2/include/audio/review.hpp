#pragma once

#include <memory>
#include <string>

#include "audio/listener.hpp"
#include "audio/rating.hpp"
#include "audio/track.hpp"

namespace audio {

class Review {
public:
    Review(std::shared_ptr<Listener> author, std::shared_ptr<Track> track, Rating rating);

    const std::shared_ptr<Listener>& author() const { return author_; }
    const std::shared_ptr<Track>& track() const { return track_; }
    const Rating& rating() const { return rating_; }

    bool isPositive() const;
    void edit(int stars, const std::string& comment);
    std::string summary() const;

    int year() const { return year_; }
    int helpfulVotes() const { return helpfulVotes_; }
    void voteHelpful();
    void setYear(int newYear);

private:
    int year_ = 0;
    int helpfulVotes_ = 0;
    std::shared_ptr<Listener> author_;
    std::shared_ptr<Track> track_;
    Rating rating_;
};

}  // namespace audio

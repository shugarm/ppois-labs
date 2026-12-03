#pragma once

#include <string>

namespace audio {

class Rating {
public:
    explicit Rating(int stars, std::string comment = "");

    int stars() const { return stars_; }
    const std::string& comment() const { return comment_; }

    void update(int newStars);
    bool isPositive() const;
    bool hasComment() const;

private:
    int stars_;
    std::string comment_;
};

}  // namespace audio

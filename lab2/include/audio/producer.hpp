#pragma once

#include <string>

#include "audio/person.hpp"

namespace audio {

class Producer : public Person {
public:
    Producer(const std::string& name, int birthYear, const std::string& country, std::string studio);

    const std::string& studio() const { return studio_; }
    int producedTracks() const { return producedTracks_; }

    void produceTrack();
    void moveToStudio(const std::string& newStudio);
    std::string describe() const override;

    int awards() const { return awards_; }
    const std::string& label() const { return label_; }
    void addAward();
    void signWithLabel(const std::string& labelName);

private:
    int awards_ = 0;
    std::string label_ = "";
    std::string studio_;
    int producedTracks_ = 0;
};

}  // namespace audio

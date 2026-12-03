#pragma once

#include <string>

#include "audio/person.hpp"

namespace audio {

class Composer : public Person {
public:
    Composer(const std::string& name, int birthYear, const std::string& country, std::string instrument);

    const std::string& instrument() const { return instrument_; }
    int worksCount() const { return worksCount_; }

    void addWork();
    bool isProlific() const;
    void changeInstrument(const std::string& newInstrument);

    const std::string& style() const { return style_; }
    int activeSince() const { return activeSince_; }
    void changeStyle(const std::string& newStyle);
    void setActiveSince(int year);

private:
    std::string style_ = "";
    int activeSince_ = 0;
    std::string instrument_;
    int worksCount_ = 0;
};

}  // namespace audio

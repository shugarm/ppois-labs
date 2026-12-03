#include "audio/composer.hpp"

#include <utility>

#include "audio/constants.hpp"
#include "audio/validation.hpp"

namespace audio {

Composer::Composer(const std::string& name, int birthYear, const std::string& country, std::string instrument)
    : Person(name, birthYear, country), instrument_(std::move(instrument)) {
    requireNonEmpty(instrument_, "instrument");
}

void Composer::addWork() { ++worksCount_; }

bool Composer::isProlific() const { return worksCount_ >= limits::kProlificWorks; }

void Composer::changeInstrument(const std::string& newInstrument) {
    requireNonEmpty(newInstrument, "instrument");
    instrument_ = newInstrument;
}

void Composer::changeStyle(const std::string& newStyle) { style_ = newStyle; }

void Composer::setActiveSince(int year) {
    requirePositive(year, "year");
    activeSince_ = year;
}

}  // namespace audio

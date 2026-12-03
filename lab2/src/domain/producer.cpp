#include "audio/producer.hpp"

#include <utility>

#include "audio/validation.hpp"

namespace audio {

Producer::Producer(const std::string& name, int birthYear, const std::string& country, std::string studio)
    : Person(name, birthYear, country), studio_(std::move(studio)) {
    requireNonEmpty(studio_, "studio");
}

void Producer::produceTrack() { ++producedTracks_; }

void Producer::moveToStudio(const std::string& newStudio) {
    requireNonEmpty(newStudio, "studio");
    studio_ = newStudio;
}

std::string Producer::describe() const { return Person::describe() + " @ " + studio_; }

void Producer::addAward() { ++awards_; }

void Producer::signWithLabel(const std::string& labelName) {
    requireNonEmpty(labelName, "label");
    label_ = labelName;
}

}  // namespace audio

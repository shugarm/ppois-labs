#include "audio/tag.hpp"

#include <algorithm>
#include <utility>

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

Tag::Tag(std::string label) : label_(std::move(label)) { requireNonEmpty(label_, "tag label"); }

void Tag::attach(const std::shared_ptr<Track>& track) {
    if (!track) {
        throw InvalidValueException("track must not be null");
    }
    if (isAttached(track->title())) {
        throw DuplicateEntryException("tag already attached: " + track->title());
    }
    tracks_.push_back(track);
}

void Tag::detach(const std::string& trackTitle) {
    auto found = std::find_if(tracks_.begin(), tracks_.end(), [&](const std::shared_ptr<Track>& track) {
        return toLower(track->title()) == toLower(trackTitle);
    });
    if (found == tracks_.end()) {
        throw NotFoundException("tag is not attached to: " + trackTitle);
    }
    tracks_.erase(found);
}

bool Tag::isAttached(const std::string& trackTitle) const {
    return std::any_of(tracks_.begin(), tracks_.end(), [&](const std::shared_ptr<Track>& track) {
        return toLower(track->title()) == toLower(trackTitle);
    });
}

int Tag::usageCount() const { return static_cast<int>(tracks_.size()); }

bool Tag::isPopular() const { return usageCount() >= limits::kPopularTagUsage; }

void Tag::recolor(const std::string& newColor) {
    requireNonEmpty(newColor, "color");
    color_ = newColor;
}

void Tag::pin() { pinned_ = true; }

}  // namespace audio

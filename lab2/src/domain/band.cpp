#include "audio/band.hpp"

#include <algorithm>
#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

Band::Band(std::string name, int formedYear) : name_(std::move(name)), formedYear_(formedYear) {
    requireNonEmpty(name_, "band name");
    requirePositive(formedYear_, "formed year");
}

void Band::addMember(const std::shared_ptr<Artist>& artist) {
    if (!artist) {
        throw InvalidValueException("member must not be null");
    }
    if (hasMember(artist->stageName())) {
        throw DuplicateEntryException("member already in band: " + artist->stageName());
    }
    members_.push_back(artist);
}

void Band::removeMember(const std::string& stageName) {
    auto found = std::find_if(members_.begin(), members_.end(),
                              [&](const std::shared_ptr<Artist>& artist) { return artist->isKnownAs(stageName); });
    if (found == members_.end()) {
        throw NotFoundException("member not found: " + stageName);
    }
    members_.erase(found);
}

bool Band::hasMember(const std::string& stageName) const {
    return std::any_of(members_.begin(), members_.end(),
                       [&](const std::shared_ptr<Artist>& artist) { return artist->isKnownAs(stageName); });
}

int Band::memberCount() const { return static_cast<int>(members_.size()); }

int Band::yearsActive(int currentYear) const { return currentYear - formedYear_; }

void Band::disband(int year) {
    if (year < formedYear_) {
        throw InvalidValueException("band cannot end before it was formed");
    }
    disbandedYear_ = year;
}

bool Band::isActive() const { return disbandedYear_ == 0; }

}  // namespace audio

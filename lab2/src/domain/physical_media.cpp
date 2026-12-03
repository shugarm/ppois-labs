#include "audio/physical_media.hpp"

#include <algorithm>
#include <utility>

#include "audio/constants.hpp"
#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

PhysicalMedia::PhysicalMedia(std::string label, std::string shelfCode)
    : label_(std::move(label)), shelfCode_(std::move(shelfCode)) {
    requireNonEmpty(label_, "media label");
    requireNonEmpty(shelfCode_, "shelf code");
}

void PhysicalMedia::wear() { wearLevel_ = std::min(limits::kMaxWearLevel, wearLevel_ + limits::kWearStep); }

void PhysicalMedia::moveTo(const std::string& newShelfCode) {
    requireNonEmpty(newShelfCode, "shelf code");
    shelfCode_ = newShelfCode;
}

bool PhysicalMedia::isPlayable() const { return wearLevel_ < limits::kWornThreshold; }

std::string PhysicalMedia::describe() const { return label_ + " [" + shelfCode_ + "]"; }

CompactDisc::CompactDisc(std::string label, std::string shelfCode, std::shared_ptr<Album> album)
    : PhysicalMedia(std::move(label), std::move(shelfCode)), album_(std::move(album)) {
    if (!album_) {
        throw InvalidValueException("album must not be null");
    }
}

int CompactDisc::freeMinutes() const {
    return limits::kCompactDiscMinutes - album_->totalDurationSeconds() / limits::kSecondsPerMinute;
}

bool CompactDisc::fitsOnDisc() const { return freeMinutes() >= 0; }

std::string CompactDisc::describe() const { return "CD " + PhysicalMedia::describe(); }

VinylRecord::VinylRecord(std::string label, std::string shelfCode, int rpm)
    : PhysicalMedia(std::move(label), std::move(shelfCode)), rpm_(rpm) {
    requirePositive(rpm_, "rpm");
}

bool VinylRecord::isLongPlay() const { return rpm_ == limits::kLongPlayRpm; }

void VinylRecord::changeSpeed(int newRpm) {
    requirePositive(newRpm, "rpm");
    rpm_ = newRpm;
}

std::string VinylRecord::describe() const { return "Vinyl " + PhysicalMedia::describe(); }

void PhysicalMedia::recordPurchase(double price, int year) {
    requireNonNegative(price, "price");
    requirePositive(year, "year");
    purchasePrice_ = price;
    purchaseYear_ = year;
}

void VinylRecord::markLimited() { limitedEdition_ = true; }

void VinylRecord::setWeight(int grams) {
    requirePositive(grams, "weight");
    weightGrams_ = grams;
}

void CompactDisc::setDiscNumber(int number) {
    requirePositive(number, "disc number");
    discNumber_ = number;
}

void CompactDisc::markRemastered() { remastered_ = true; }

}  // namespace audio

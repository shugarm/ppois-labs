#include "audio/license.hpp"

#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

License::License(std::string holder, std::string type, int expiryYear)
    : holder_(std::move(holder)), type_(std::move(type)), expiryYear_(expiryYear) {
    requireNonEmpty(holder_, "license holder");
    requireNonEmpty(type_, "license type");
    requirePositive(expiryYear_, "expiry year");
}

bool License::isValidIn(int year) const { return year <= expiryYear_; }

void License::requireValid(int year) const {
    if (!isValidIn(year)) {
        throw LicenseException("license of " + holder_ + " has expired");
    }
}

void License::renew(int newExpiryYear) {
    if (newExpiryYear <= expiryYear_) {
        throw LicenseException("new expiry year must be later than the current one");
    }
    expiryYear_ = newExpiryYear;
}

void License::changeTerritory(const std::string& newTerritory) {
    requireNonEmpty(newTerritory, "territory");
    territory_ = newTerritory;
}

void License::allowTransfer() { transferable_ = true; }

}  // namespace audio

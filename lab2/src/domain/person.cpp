#include "audio/person.hpp"

#include <utility>

#include "audio/constants.hpp"
#include "audio/validation.hpp"

namespace audio {

Person::Person(std::string name, int birthYear, std::string country)
    : name_(std::move(name)), birthYear_(birthYear), country_(std::move(country)) {
    requireNonEmpty(name_, "name");
    requirePositive(birthYear_, "birth year");
}

int Person::ageIn(int year) const { return year - birthYear_; }

bool Person::isAdultIn(int year) const { return ageIn(year) >= limits::kAdultAge; }

void Person::relocate(const std::string& newCountry) {
    requireNonEmpty(newCountry, "country");
    country_ = newCountry;
}

std::string Person::describe() const { return name_ + " (" + country_ + ")"; }

}  // namespace audio

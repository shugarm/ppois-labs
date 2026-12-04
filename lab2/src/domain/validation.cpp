#include "audio/validation.hpp"

#include <algorithm>
#include <cctype>

#include "audio/exceptions.hpp"

namespace audio {

void requireNonEmpty(const std::string& value, const std::string& field) {
    if (value.empty()) {
        throw InvalidValueException(field + " must not be empty");
    }
}

void requirePositive(double value, const std::string& field) {
    if (value <= 0) {
        throw InvalidValueException(field + " must be positive");
    }
}

void requireNonNegative(double value, const std::string& field) {
    if (value < 0) {
        throw InvalidValueException(field + " must not be negative");
    }
}

void requireInRange(int value, int minimum, int maximum, const std::string& field) {
    if (value < minimum || value > maximum) {
        throw InvalidValueException(field + " is out of range");
    }
}

std::string toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char symbol) { return std::tolower(symbol); });
    return text;
}

bool containsIgnoreCase(const std::string& text, const std::string& part) {
    return toLower(text).find(toLower(part)) != std::string::npos;
}

}  // namespace audio

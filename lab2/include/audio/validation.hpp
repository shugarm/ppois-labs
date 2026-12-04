#pragma once

#include <string>

namespace audio {

void requireNonEmpty(const std::string& value, const std::string& field);
void requirePositive(double value, const std::string& field);
void requireNonNegative(double value, const std::string& field);
void requireInRange(int value, int minimum, int maximum, const std::string& field);
std::string toLower(std::string text);
bool containsIgnoreCase(const std::string& text, const std::string& part);

}  // namespace audio

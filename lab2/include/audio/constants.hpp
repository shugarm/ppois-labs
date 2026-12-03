#pragma once

namespace audio::limits {

constexpr int kAdultAge = 18;
constexpr int kMinRating = 1;
constexpr int kMaxRating = 5;
constexpr int kPositiveRating = 4;
constexpr int kMinVolume = 0;
constexpr int kMaxVolume = 100;
constexpr int kVolumeStep = 10;
constexpr int kInitialVolume = 50;
constexpr int kMinEqualizerLevel = -12;
constexpr int kMaxEqualizerLevel = 12;
constexpr int kBassPresetLevel = 8;
constexpr int kRockPresetLevel = 5;
constexpr int kLongTrackSeconds = 360;
constexpr int kSecondsPerMinute = 60;
constexpr int kLongPlayMinutes = 30;
constexpr int kCompactDiscMinutes = 80;
constexpr int kLongPlayRpm = 33;
constexpr int kProlificWorks = 20;
constexpr int kHeavyListenerMinutes = 6000;
constexpr int kMainstreamPopularity = 50;
constexpr int kHistoryCapacity = 100;
constexpr int kBitsPerByte = 8;
constexpr int kKilobytesPerMegabyte = 1024;
constexpr int kMaxWearLevel = 100;
constexpr int kWearStep = 10;
constexpr int kWornThreshold = 70;
constexpr int kMonthsPerYear = 12;
constexpr int kPopularTagUsage = 5;
constexpr int kDefaultRecommendations = 5;
constexpr int kMinReliableRating = 3;
constexpr int kMaxBalance = 10;

}  // namespace audio::limits

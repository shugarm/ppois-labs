#pragma once

#include <string>

#include "audio/library.hpp"

namespace audio {

constexpr char kCsvSeparator = ';';

class CsvExporter {
public:
    std::string toLine(const Track& track) const;
    std::string exportLibrary(const Library& library) const;
};

}  // namespace audio

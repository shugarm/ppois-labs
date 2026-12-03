#include "audio/csv_importer.hpp"

#include <sstream>

#include "audio/csv_exporter.hpp"
#include "audio/exceptions.hpp"

namespace audio {

namespace {

constexpr size_t kFieldCount = 5;

std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> fields;
    std::istringstream stream(line);
    std::string field;
    while (std::getline(stream, field, kCsvSeparator)) {
        fields.push_back(field);
    }
    return fields;
}

int toNumber(const std::string& text) {
    try {
        return std::stoi(text);
    } catch (const std::exception&) {
        throw ImportException("not a number: " + text);
    }
}

}  // namespace

TrackRecord CsvImporter::parseLine(const std::string& line) const {
    auto fields = split(line);
    if (fields.size() != kFieldCount) {
        throw ImportException("expected 5 fields in line: " + line);
    }
    return TrackRecord{fields[0], fields[1], fields[2], toNumber(fields[3]), toNumber(fields[4])};
}

std::vector<TrackRecord> CsvImporter::parseAll(const std::string& text) const {
    std::vector<TrackRecord> records;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty()) {
            records.push_back(parseLine(line));
        }
    }
    return records;
}

}  // namespace audio

#include "cli/console.hpp"

#include <iostream>

#include "audio/exceptions.hpp"

namespace cli {

namespace {
constexpr const char* kExitChoice = "0";
constexpr const char* kDefaultFormat = "mp3";
}  // namespace

Console::Console(std::istream& input, std::ostream& output, audio::CollectionSystem& system)
    : input_(input), output_(output), system_(system) {
    actions_ = {
        {"1", [this] { addTrack(); }},      {"2", [this] { listTracks(); }},     {"3", [this] { searchTracks(); }},
        {"4", [this] { removeTrack(); }},   {"5", [this] { createPlaylist(); }}, {"6", [this] { addToPlaylist(); }},
        {"7", [this] { showPlaylists(); }}, {"8", [this] { playTrack(); }},      {"9", [this] { recommend(); }},
        {"10", [this] { importCsv(); }},    {"11", [this] { exportCsv(); }},     {"12", [this] { showReport(); }}};
}

void Console::run() {
    std::string choice;
    do {
        printMenu();
        choice = ask("Choose an option: ");
    } while (choice != kExitChoice && handleChoice(choice));
    output_ << "Goodbye!\n";
}

void Console::printMenu() {
    output_ << "\n=== Audio collection ===\n"
            << "1. Add track\n2. List tracks\n3. Search tracks\n4. Remove track\n"
            << "5. Create playlist\n6. Add track to playlist\n7. Show playlists\n8. Play track\n"
            << "9. Recommendations\n10. Import CSV\n11. Export CSV\n12. Report\n0. Exit\n";
}

bool Console::handleChoice(const std::string& choice) {
    auto found = actions_.find(choice);
    if (found == actions_.end()) {
        output_ << "Unknown option: " << choice << "\n";
        return !input_.eof();
    }
    try {
        found->second();
    } catch (const audio::AudioException& error) {
        output_ << "Error: " << error.what() << "\n";
    }
    return !input_.eof();
}

std::string Console::ask(const std::string& prompt) {
    output_ << prompt;
    std::string line;
    std::getline(input_, line);
    return line;
}

int Console::askNumber(const std::string& prompt) {
    std::string text = ask(prompt);
    try {
        return std::stoi(text);
    } catch (const std::exception&) {
        throw audio::InvalidValueException("not a number: " + text);
    }
}

void Console::printTracks(const std::vector<std::shared_ptr<audio::Track>>& tracks) {
    if (tracks.empty()) {
        output_ << "No tracks found.\n";
    }
    for (const auto& track : tracks) {
        output_ << "- " << track->title() << " (" << track->formattedDuration() << ")\n";
    }
}

void Console::addTrack() {
    audio::TrackRecord record;
    record.title = ask("Title: ");
    record.artist = ask("Artist: ");
    record.genre = ask("Genre: ");
    record.durationSeconds = askNumber("Duration (seconds): ");
    record.bitrateKbps = askNumber("Bitrate (kbps): ");
    system_.addTrack(record, kDefaultFormat);
    output_ << "Track added.\n";
}

void Console::listTracks() { printTracks(system_.library().tracks()); }

void Console::searchTracks() { printTracks(system_.search(ask("Search text: "))); }

void Console::removeTrack() {
    system_.removeTrack(ask("Title: "));
    output_ << "Track removed.\n";
}

void Console::createPlaylist() {
    system_.createPlaylist(ask("Playlist name: "));
    output_ << "Playlist created.\n";
}

void Console::addToPlaylist() {
    std::string playlistName = ask("Playlist name: ");
    system_.addToPlaylist(playlistName, ask("Track title: "));
    output_ << "Track added to playlist.\n";
}

void Console::showPlaylists() {
    for (const auto& name : system_.playlistNames()) {
        output_ << "- " << name << " (" << system_.findPlaylist(name)->size() << " tracks)\n";
    }
}

void Console::playTrack() {
    auto track = system_.playTrack(ask("Title: "));
    output_ << "Now playing: " << track->title() << "\n";
}

void Console::recommend() { printTracks(system_.recommend(ask("Genre: "))); }

void Console::importCsv() {
    std::string text;
    for (std::string line = ask("CSV line (empty to finish): "); !line.empty(); line = ask("CSV line: ")) {
        text += line + "\n";
    }
    output_ << "Imported tracks: " << system_.importCsv(text) << "\n";
}

void Console::exportCsv() { output_ << system_.exportCsv(); }

void Console::showReport() { output_ << system_.report(); }

}  // namespace cli

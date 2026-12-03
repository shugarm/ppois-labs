#pragma once

#include <functional>
#include <iosfwd>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "audio/collection_system.hpp"

namespace cli {

class Console {
public:
    Console(std::istream& input, std::ostream& output, audio::CollectionSystem& system);

    void run();

private:
    using Action = std::function<void()>;

    void printMenu();
    bool handleChoice(const std::string& choice);
    std::string ask(const std::string& prompt);
    int askNumber(const std::string& prompt);
    void printTracks(const std::vector<std::shared_ptr<audio::Track>>& tracks);

    void addTrack();
    void listTracks();
    void searchTracks();
    void removeTrack();
    void createPlaylist();
    void addToPlaylist();
    void showPlaylists();
    void playTrack();
    void recommend();
    void importCsv();
    void exportCsv();
    void showReport();

    std::istream& input_;
    std::ostream& output_;
    audio::CollectionSystem& system_;
    std::map<std::string, Action> actions_;
};

}  // namespace cli

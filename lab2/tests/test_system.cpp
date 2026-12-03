#include <sstream>

#include "audio/collection_system.hpp"
#include "audio/exceptions.hpp"
#include "cli/console.hpp"
#include "test_framework.hpp"

using namespace audio;

namespace {

TrackRecord record(const std::string& title, int seconds = 200) {
    return TrackRecord{title, "Queen", "Rock", seconds, 320};
}

std::string runConsole(CollectionSystem& system, const std::string& script) {
    std::istringstream input(script);
    std::ostringstream output;
    cli::Console console(input, output, system);
    console.run();
    return output.str();
}

bool contains(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

}  // namespace

TEST(system_adds_and_finds_tracks) {
    CollectionSystem system;
    system.addTrack(record("One"), "mp3");
    system.addTrack(record("Two"), "flac");
    CHECK_EQ(system.library().trackCount(), 2);
    CHECK_EQ(system.search("on").size(), 1u);
    CHECK_EQ(system.library().artists().size(), 1u);
    CHECK_EQ(system.findGenre("rock")->name(), "Rock");
    CHECK_EQ(system.findFormat("FLAC")->name(), "flac");
    system.removeTrack("One");
    CHECK_EQ(system.library().trackCount(), 1);
}

TEST(system_rejects_unknown_references) {
    CollectionSystem system;
    CHECK_THROWS(system.findGenre("none"), NotFoundException);
    CHECK_THROWS(system.findFormat("ogg"), NotFoundException);
    CHECK_THROWS(system.addTrack(record("One"), "ogg"), NotFoundException);
    CHECK_THROWS(system.findPlaylist("none"), NotFoundException);
    CHECK_THROWS(system.playTrack("none"), NotFoundException);
    CHECK_THROWS(system.addToPlaylist("none", "x"), NotFoundException);
}

TEST(system_registers_genres_and_artists_once) {
    CollectionSystem system;
    system.registerGenre("Jazz", "Smooth");
    CHECK_THROWS(system.registerGenre("jazz", ""), DuplicateEntryException);
    system.registerArtist("Miles");
    CHECK_THROWS(system.registerArtist("Miles"), DuplicateEntryException);
    system.addTrack(TrackRecord{"Blue", "Miles", "Jazz", 300, 320}, "mp3");
    CHECK_EQ(system.library().artists().size(), 1u);
}

TEST(system_manages_playlists) {
    CollectionSystem system;
    system.addTrack(record("One"), "mp3");
    system.createPlaylist("Mix");
    system.addToPlaylist("mix", "One");
    CHECK_EQ(system.findPlaylist("Mix")->size(), 1);
    CHECK_EQ(system.playlistNames().size(), 1u);
    CHECK_THROWS(system.createPlaylist("MIX"), DuplicateEntryException);
    CHECK_THROWS(system.addToPlaylist("Mix", "Missing"), NotFoundException);
}

TEST(system_plays_tracks_and_reports) {
    CollectionSystem system;
    system.addTrack(record("One", 600), "mp3");
    system.playTrack("One");
    CHECK_EQ(system.history().size(), 1);
    CHECK(system.player().isPlaying());
    CHECK_EQ(system.findGenre("Rock")->popularity(), 1);
    CHECK(contains(system.report(), "Total plays: 1"));
    CHECK(contains(system.report(), "Total minutes: 10"));
    CHECK_EQ(system.recommend("rock").size(), 1u);
}

TEST(system_imports_and_exports_csv) {
    CollectionSystem system;
    CHECK_EQ(system.importCsv("A;Queen;Rock;100;128\nB;Queen;Pop;200;128\n"), 2);
    CHECK_EQ(system.exportCsv(), "A;Queen;Rock;100;128\nB;Queen;Pop;200;128\n");
    CHECK_THROWS(system.importCsv("broken"), ImportException);
}

TEST(console_adds_and_lists_tracks) {
    CollectionSystem system;
    std::string output = runConsole(system, "1\nSong\nQueen\nRock\n200\n320\n2\n0\n");
    CHECK(contains(output, "Track added."));
    CHECK(contains(output, "- Song (3:20)"));
    CHECK(contains(output, "Goodbye!"));
}

TEST(console_reports_errors_and_unknown_options) {
    CollectionSystem system;
    std::string output = runConsole(system, "99\n1\nSong\nQueen\nRock\nabc\n0\n");
    CHECK(contains(output, "Unknown option: 99"));
    CHECK(contains(output, "Error: not a number: abc"));
}

TEST(console_searches_and_removes_tracks) {
    CollectionSystem system;
    system.addTrack(record("Hello"), "mp3");
    std::string output = runConsole(system, "3\nhel\n3\nzzz\n4\nHello\n2\n0\n");
    CHECK(contains(output, "- Hello"));
    CHECK(contains(output, "No tracks found."));
    CHECK(contains(output, "Track removed."));
}

TEST(console_manages_playlists_and_playback) {
    CollectionSystem system;
    system.addTrack(record("Hello"), "mp3");
    std::string script = "5\nMix\n6\nMix\nHello\n7\n8\nHello\n9\nRock\n0\n";
    std::string output = runConsole(system, script);
    CHECK(contains(output, "Playlist created."));
    CHECK(contains(output, "Track added to playlist."));
    CHECK(contains(output, "- Mix (1 tracks)"));
    CHECK(contains(output, "Now playing: Hello"));
}

TEST(console_imports_exports_and_reports) {
    CollectionSystem system;
    std::string output = runConsole(system, "10\nA;Queen;Rock;100;128\n\n11\n12\n0\n");
    CHECK(contains(output, "Imported tracks: 1"));
    CHECK(contains(output, "A;Queen;Rock;100;128"));
    CHECK(contains(output, "Tracks: 1"));
}

TEST(console_stops_when_input_ends) {
    CollectionSystem system;
    std::string output = runConsole(system, "");
    CHECK(contains(output, "Goodbye!"));
    output = runConsole(system, "99\n");
    CHECK(contains(output, "Unknown option: 99"));
    output = runConsole(system, "2");
    CHECK(contains(output, "No tracks found."));
}

#include "audio/csv_exporter.hpp"
#include "audio/csv_importer.hpp"
#include "audio/exceptions.hpp"
#include "audio/library.hpp"
#include "audio/play_history.hpp"
#include "audio/play_queue.hpp"
#include "audio/playlist.hpp"
#include "audio/recommender.hpp"
#include "audio/search_engine.hpp"
#include "audio/smart_playlist.hpp"
#include "audio/statistics.hpp"
#include "audio/tag.hpp"
#include "fixtures.hpp"
#include "test_framework.hpp"

using namespace audio;

namespace {

Library filledLibrary() {
    Library library("Main");
    library.addTrack(fixtures::song("Alpha", 100));
    library.addTrack(fixtures::song("Beta", 400));
    library.addTrack(fixtures::song("Gamma", 200));
    return library;
}

}  // namespace

TEST(playlist_manages_tracks) {
    Playlist playlist("Mix", fixtures::listener());
    playlist.add(fixtures::song("One", 100));
    playlist.add(fixtures::song("Two", 200));
    CHECK_EQ(playlist.size(), 2);
    CHECK_EQ(playlist.totalDurationSeconds(), 300);
    CHECK(playlist.contains("one"));
    CHECK_EQ(playlist.name(), "Mix");
    CHECK_EQ(playlist.owner()->name(), "Masha");
    CHECK_EQ(playlist.tracks().size(), 2u);
    playlist.remove("One");
    CHECK_EQ(playlist.size(), 1);
    playlist.rename("New");
    CHECK_EQ(playlist.name(), "New");
    playlist.clear();
    CHECK_EQ(playlist.size(), 0);
}

TEST(playlist_moves_tracks) {
    Playlist playlist("Mix", fixtures::listener());
    playlist.add(fixtures::song("One"));
    playlist.add(fixtures::song("Two"));
    playlist.moveTrack(0, 1);
    CHECK_EQ(playlist.tracks()[0]->title(), "Two");
    CHECK_THROWS(playlist.moveTrack(-1, 0), PlaylistException);
    CHECK_THROWS(playlist.moveTrack(0, 2), PlaylistException);
    CHECK_THROWS(playlist.moveTrack(2, 0), PlaylistException);
    CHECK_THROWS(playlist.moveTrack(0, -1), PlaylistException);
}

TEST(playlist_rejects_bad_input) {
    Playlist playlist("Mix", fixtures::listener());
    playlist.add(fixtures::song("One"));
    CHECK_THROWS(playlist.add(nullptr), InvalidValueException);
    CHECK_THROWS(playlist.add(fixtures::song("one")), DuplicateEntryException);
    CHECK_THROWS(playlist.remove("Missing"), NotFoundException);
    CHECK_THROWS(playlist.rename(""), InvalidValueException);
    CHECK_THROWS(Playlist("", fixtures::listener()), InvalidValueException);
}

TEST(smart_playlist_filters_tracks) {
    SmartPlaylist smart("Rock", fixtures::listener(), "rock", 300);
    CHECK(smart.tryAdd(fixtures::song("Short", 100)));
    CHECK(!smart.tryAdd(fixtures::song("Long", 500)));
    CHECK(!smart.tryAdd(fixtures::song("Short", 100)));
    CHECK(!smart.tryAdd(nullptr));
    CHECK_EQ(smart.size(), 1);
    CHECK_EQ(smart.genreFilter(), "rock");
    CHECK_EQ(smart.maxDurationSeconds(), 300);
}

TEST(smart_playlist_rejects_other_genres) {
    SmartPlaylist smart("Pop", fixtures::listener(), "pop", 300);
    CHECK(!smart.accepts(*fixtures::song()));
    auto info = fixtures::info();
    info.genre = nullptr;
    CHECK(!smart.accepts(Track(info)));
    smart.changeFilter("rock", 400);
    CHECK(smart.accepts(*fixtures::song("X", 350)));
    CHECK_THROWS(smart.changeFilter("", 400), InvalidValueException);
    CHECK_THROWS(smart.changeFilter("rock", 0), InvalidValueException);
    CHECK_THROWS(SmartPlaylist("S", fixtures::listener(), "", 10), InvalidValueException);
    CHECK_THROWS(SmartPlaylist("S", fixtures::listener(), "rock", 0), InvalidValueException);
}

TEST(tag_attaches_tracks) {
    Tag tag("chill");
    tag.attach(fixtures::song("One"));
    CHECK(tag.isAttached("one"));
    CHECK_EQ(tag.usageCount(), 1);
    CHECK(!tag.isPopular());
    CHECK_EQ(tag.label(), "chill");
    CHECK_EQ(tag.tracks().size(), 1u);
    tag.detach("One");
    CHECK_EQ(tag.usageCount(), 0);
}

TEST(tag_becomes_popular_and_validates) {
    Tag tag("hits");
    for (int index = 0; index < 5; ++index) {
        tag.attach(fixtures::song("Track" + std::to_string(index)));
    }
    CHECK(tag.isPopular());
    CHECK_THROWS(tag.attach(nullptr), InvalidValueException);
    CHECK_THROWS(tag.attach(fixtures::song("Track0")), DuplicateEntryException);
    CHECK_THROWS(tag.detach("Missing"), NotFoundException);
    CHECK_THROWS(Tag(""), InvalidValueException);
}

TEST(queue_navigates_tracks) {
    PlayQueue queue;
    CHECK(queue.isEmpty());
    queue.enqueue(fixtures::song("One"));
    queue.enqueue(fixtures::song("Two"));
    CHECK_EQ(queue.current()->title(), "One");
    CHECK_EQ(queue.remaining(), 1);
    CHECK_EQ(queue.next()->title(), "Two");
    CHECK_EQ(queue.currentIndex(), 1);
    CHECK_EQ(queue.previous()->title(), "One");
    CHECK_EQ(queue.tracks().size(), 2u);
    queue.clear();
    CHECK_EQ(queue.remaining(), 0);
}

TEST(queue_handles_edges) {
    PlayQueue queue;
    CHECK_THROWS(queue.current(), EmptyCollectionException);
    CHECK_THROWS(queue.next(), EmptyCollectionException);
    CHECK_THROWS(queue.enqueue(nullptr), InvalidValueException);
    queue.enqueue(fixtures::song("One"));
    CHECK_THROWS(queue.previous(), PlaybackException);
    CHECK_THROWS(queue.next(), PlaybackException);
    queue.setRepeat(true);
    CHECK(queue.repeat());
    CHECK_EQ(queue.next()->title(), "One");
}

TEST(history_records_with_capacity) {
    PlayHistory history(2);
    history.record(fixtures::song("One"));
    history.record(fixtures::song("Two"));
    history.record(fixtures::song("Two"));
    CHECK_EQ(history.size(), 2);
    CHECK_EQ(history.countOf("two"), 2);
    CHECK_EQ(history.last()->title(), "Two");
    CHECK_EQ(history.capacity(), 2);
    CHECK_EQ(history.entries().size(), 2u);
    history.clear();
    CHECK_EQ(history.size(), 0);
}

TEST(history_rejects_bad_input) {
    PlayHistory history(1);
    CHECK_THROWS(history.last(), EmptyCollectionException);
    CHECK_THROWS(history.record(nullptr), InvalidValueException);
    CHECK_THROWS(PlayHistory(0), InvalidValueException);
}

TEST(library_stores_tracks) {
    auto library = filledLibrary();
    CHECK_EQ(library.trackCount(), 3);
    CHECK_EQ(library.totalDurationSeconds(), 700);
    CHECK(library.findTrack("ALPHA") != nullptr);
    CHECK(library.findTrack("none") == nullptr);
    CHECK_EQ(library.name(), "Main");
    library.removeTrack("Alpha");
    CHECK_EQ(library.trackCount(), 2);
}

TEST(library_stores_albums_and_artists) {
    Library library("Main");
    library.addAlbum(std::make_shared<Album>("Opera", 1975, fixtures::artist()));
    library.addArtist(fixtures::artist("Queen"));
    CHECK_EQ(library.albums().size(), 1u);
    CHECK_EQ(library.artists().size(), 1u);
    CHECK(library.findArtist("QUEEN") != nullptr);
    CHECK(library.findArtist("Nobody") == nullptr);
}

TEST(library_rejects_bad_input) {
    auto library = filledLibrary();
    CHECK_THROWS(library.addTrack(nullptr), InvalidValueException);
    CHECK_THROWS(library.addTrack(fixtures::song("alpha")), DuplicateEntryException);
    CHECK_THROWS(library.removeTrack("Missing"), NotFoundException);
    CHECK_THROWS(library.addAlbum(nullptr), InvalidValueException);
    CHECK_THROWS(library.addArtist(nullptr), InvalidValueException);
    library.addArtist(fixtures::artist("Queen"));
    CHECK_THROWS(library.addArtist(fixtures::artist("queen")), DuplicateEntryException);
    CHECK_THROWS(Library(""), InvalidValueException);
}

TEST(search_finds_tracks) {
    auto library = filledLibrary();
    SearchEngine engine(library);
    CHECK_EQ(engine.byTitle("AL").size(), 1u);
    CHECK_EQ(engine.byArtist("queen").size(), 3u);
    CHECK_EQ(engine.byGenre("rock").size(), 3u);
    CHECK_EQ(engine.byGenre("pop").size(), 0u);
    CHECK_EQ(engine.longerThan(150).size(), 2u);
    CHECK_EQ(engine.sortedByDuration()[0]->title(), "Alpha");
}

TEST(search_skips_tracks_without_genre) {
    Library library("Main");
    auto info = fixtures::info();
    info.genre = nullptr;
    library.addTrack(std::make_shared<Track>(info));
    CHECK_EQ(SearchEngine(library).byGenre("rock").size(), 0u);
}

TEST(statistics_summarises_library) {
    auto library = filledLibrary();
    library.findTrack("Beta")->play();
    Statistics statistics(library);
    CHECK_EQ(statistics.totalPlays(), 1);
    CHECK_NEAR(statistics.averageDurationSeconds(), 700.0 / 3);
    CHECK_EQ(statistics.mostPlayed()->title(), "Beta");
    CHECK_EQ(statistics.countByGenre("rock"), 3);
    CHECK_EQ(statistics.totalMinutes(), 11);
}

TEST(statistics_handles_empty_library) {
    Library library("Empty");
    Statistics statistics(library);
    CHECK_THROWS(statistics.averageDurationSeconds(), EmptyCollectionException);
    CHECK_THROWS(statistics.mostPlayed(), EmptyCollectionException);
    CHECK_EQ(statistics.countByGenre("rock"), 0);
}

TEST(recommender_suggests_tracks) {
    auto library = filledLibrary();
    library.findTrack("Gamma")->play();
    Recommender recommender(library);
    CHECK_EQ(recommender.byGenre("rock", 2).size(), 2u);
    CHECK_EQ(recommender.byGenre("rock", 10).size(), 3u);
    CHECK_EQ(recommender.similarTo(*library.findTrack("Alpha"), 10).size(), 2u);
    CHECK_EQ(recommender.topPlayed(1)[0]->title(), "Gamma");
    CHECK_THROWS(recommender.byGenre("rock", 0), InvalidValueException);
}

TEST(recommender_ignores_tracks_without_genre) {
    auto library = filledLibrary();
    auto info = fixtures::info("NoGenre");
    info.genre = nullptr;
    library.addTrack(std::make_shared<Track>(info));
    Recommender recommender(library);
    CHECK_EQ(recommender.byGenre("rock", 10).size(), 3u);
    CHECK_EQ(recommender.similarTo(*library.findTrack("NoGenre"), 10).size(), 0u);
}

TEST(csv_roundtrip) {
    auto library = filledLibrary();
    std::string text = CsvExporter().exportLibrary(library);
    auto records = CsvImporter().parseAll(text);
    CHECK_EQ(records.size(), 3u);
    CHECK_EQ(records[0].title, "Alpha");
    CHECK_EQ(records[0].artist, "Queen");
    CHECK_EQ(records[0].genre, "Rock");
    CHECK_EQ(records[0].durationSeconds, 100);
    CHECK_EQ(records[0].bitrateKbps, 320);
}

TEST(csv_exports_tracks_without_links) {
    auto info = fixtures::info("Solo");
    info.artist = nullptr;
    info.genre = nullptr;
    CHECK_EQ(CsvExporter().toLine(Track(info)), "Solo;;;300;320");
}

TEST(csv_importer_rejects_bad_lines) {
    CsvImporter importer;
    CHECK_THROWS(importer.parseLine("only;three;fields"), ImportException);
    CHECK_THROWS(importer.parseLine("a;b;c;ten;320"), ImportException);
    CHECK_EQ(importer.parseAll("\n").size(), 0u);
}

#include "audio/album.hpp"
#include "audio/audio_book.hpp"
#include "audio/exceptions.hpp"
#include "audio/lyrics.hpp"
#include "audio/podcast_episode.hpp"
#include "audio/rating.hpp"
#include "fixtures.hpp"
#include "test_framework.hpp"

using namespace audio;

TEST(format_checks_bitrate_and_size) {
    AudioFormat flac("flac", true, 1411);
    CHECK(flac.supportsBitrate(1000));
    CHECK(!flac.supportsBitrate(2000));
    CHECK(!flac.supportsBitrate(0));
    CHECK(!flac.isCompressed());
    CHECK(fixtures::mp3()->isCompressed());
    CHECK_NEAR(fixtures::mp3()->estimateSizeMb(60, 128), 0.9375);
    CHECK_EQ(flac.name(), "flac");
    CHECK(flac.isLossless());
    CHECK_EQ(flac.maxBitrateKbps(), 1411);
    CHECK_THROWS(AudioFormat("", true, 100), InvalidValueException);
    CHECK_THROWS(AudioFormat("x", true, 0), InvalidValueException);
}

TEST(genre_gets_popular) {
    Genre genre("Jazz", "Smooth");
    CHECK(!genre.isMainstream());
    genre.increasePopularity(50);
    CHECK(genre.isMainstream());
    CHECK(genre.matches("JAZZ"));
    genre.updateDescription("Swing");
    CHECK_EQ(genre.description(), "Swing");
    CHECK_EQ(genre.popularity(), 50);
    CHECK_EQ(genre.name(), "Jazz");
    CHECK_THROWS(genre.increasePopularity(0), InvalidValueException);
    CHECK_THROWS(Genre("", ""), InvalidValueException);
}

TEST(lyrics_counts_and_searches_words) {
    Lyrics lyrics("is this the real life", "en");
    CHECK_EQ(lyrics.wordCount(), 5);
    CHECK(lyrics.contains("REAL"));
    CHECK(!lyrics.contains("fantasy"));
    CHECK(lyrics.isInLanguage("EN"));
    CHECK_EQ(lyrics.text(), "is this the real life");
    CHECK_EQ(lyrics.language(), "en");
    CHECK_THROWS(Lyrics("", "en"), InvalidValueException);
    CHECK_THROWS(Lyrics("text", ""), InvalidValueException);
}

TEST(rating_validates_stars) {
    Rating rating(5, "great");
    CHECK(rating.isPositive());
    CHECK(rating.hasComment());
    rating.update(2);
    CHECK(!rating.isPositive());
    CHECK_EQ(rating.stars(), 2);
    CHECK_EQ(rating.comment(), "great");
    CHECK(!Rating(3).hasComment());
    CHECK_THROWS(Rating(0), InvalidRatingException);
    CHECK_THROWS(Rating(6), InvalidRatingException);
    CHECK_THROWS(rating.update(9), InvalidRatingException);
}

TEST(track_exposes_metadata_and_plays) {
    auto track = fixtures::song();
    track->play();
    CHECK_EQ(track->playCount(), 1);
    CHECK_EQ(track->title(), "Bohemian");
    CHECK_EQ(track->durationSeconds(), 300);
    CHECK_EQ(track->bitrateKbps(), 320);
    CHECK_EQ(track->format()->name(), "mp3");
    CHECK_EQ(track->genre()->name(), "Rock");
    CHECK(track->isBy("queen"));
    CHECK(!track->isLong());
    CHECK(fixtures::song("Long", 400)->isLong());
    CHECK_NEAR(track->sizeMb(), 11.71875);
}

TEST(track_formats_duration) {
    CHECK_EQ(fixtures::song("A", 65)->formattedDuration(), "1:05");
    CHECK_EQ(fixtures::song("B", 125)->formattedDuration(), "2:05");
    CHECK_EQ(fixtures::song("C", 130)->formattedDuration(), "2:10");
}

TEST(track_can_be_renamed_and_regenred) {
    auto track = fixtures::song();
    track->rename("Another");
    CHECK_EQ(track->title(), "Another");
    track->changeGenre(std::make_shared<Genre>("Pop", ""));
    CHECK_EQ(track->genre()->name(), "Pop");
    CHECK_THROWS(track->rename(""), InvalidValueException);
}

TEST(track_without_artist_is_not_by_anyone) {
    auto info = fixtures::info();
    info.artist = nullptr;
    Track track(info);
    CHECK(!track.isBy("Queen"));
    CHECK_EQ(track.kind(), "track");
}

TEST(track_rejects_invalid_info) {
    auto info = fixtures::info();
    info.title = "";
    CHECK_THROWS(Track(info), InvalidValueException);
    info = fixtures::info("T", 0);
    CHECK_THROWS(Track(info), InvalidDurationException);
    info = fixtures::info();
    info.bitrateKbps = 9999;
    CHECK_THROWS(Track(info), InvalidFormatException);
    info = fixtures::info();
    info.format = nullptr;
    CHECK_THROWS(Track(info), InvalidFormatException);
}

TEST(song_handles_lyrics_and_explicit_flag) {
    auto song = fixtures::song();
    CHECK(!song->hasLyrics());
    song->attachLyrics(std::make_shared<Lyrics>("words", "en"));
    CHECK(song->hasLyrics());
    CHECK_EQ(song->lyrics()->text(), "words");
    CHECK(!song->isExplicit());
    song->markExplicit();
    CHECK(song->isExplicit());
    CHECK_EQ(song->kind(), "song");
    CHECK_THROWS(song->attachLyrics(nullptr), InvalidValueException);
}

TEST(podcast_episode_numbers) {
    PodcastEpisode episode(fixtures::info(), "Show", "Host", 1);
    CHECK(episode.isPremiere());
    CHECK_EQ(episode.nextEpisodeNumber(), 2);
    CHECK_EQ(episode.kind(), "podcast");
    CHECK_EQ(episode.showName(), "Show");
    CHECK_EQ(episode.host(), "Host");
    CHECK_EQ(episode.episodeNumber(), 1);
    CHECK(!PodcastEpisode(fixtures::info(), "Show", "Host", 2).isPremiere());
    CHECK_THROWS(PodcastEpisode(fixtures::info(), "", "Host", 1), InvalidValueException);
    CHECK_THROWS(PodcastEpisode(fixtures::info(), "Show", "", 1), InvalidValueException);
    CHECK_THROWS(PodcastEpisode(fixtures::info(), "Show", "Host", 0), InvalidValueException);
}

TEST(audio_book_progress) {
    AudioBook book(fixtures::info(), "Narrator", 4);
    CHECK(!book.isFinished());
    book.advanceChapter();
    CHECK_EQ(book.currentChapter(), 2);
    CHECK_NEAR(book.progressPercent(), 50.0);
    CHECK_EQ(book.kind(), "audiobook");
    CHECK_EQ(book.narrator(), "Narrator");
    CHECK_EQ(book.chapterCount(), 4);
    book.advanceChapter();
    book.advanceChapter();
    CHECK(book.isFinished());
    CHECK_THROWS(book.advanceChapter(), PlaybackException);
    CHECK_THROWS(AudioBook(fixtures::info(), "", 4), InvalidValueException);
    CHECK_THROWS(AudioBook(fixtures::info(), "N", 0), InvalidValueException);
}

TEST(album_manages_tracks) {
    Album album("Opera", 1975, fixtures::artist());
    album.addTrack(fixtures::song("One", 100));
    album.addTrack(fixtures::song("Two", 200));
    CHECK_EQ(album.trackCount(), 2);
    CHECK_EQ(album.totalDurationSeconds(), 300);
    CHECK(album.findTrack("one") != nullptr);
    CHECK(!album.isLongPlay());
    CHECK_EQ(album.title(), "Opera");
    CHECK_EQ(album.year(), 1975);
    CHECK_EQ(album.artist()->stageName(), "Queen");
    CHECK_EQ(album.tracks().size(), 2u);
    album.removeTrack("One");
    CHECK_EQ(album.trackCount(), 1);
}

TEST(album_detects_long_play) {
    Album album("Long", 1980, fixtures::artist());
    album.addTrack(fixtures::song("Epic", 1800));
    CHECK(album.isLongPlay());
}

TEST(album_rejects_bad_input) {
    Album album("Opera", 1975, fixtures::artist());
    album.addTrack(fixtures::song("One"));
    CHECK_THROWS(album.addTrack(nullptr), InvalidValueException);
    CHECK_THROWS(album.addTrack(fixtures::song("ONE")), DuplicateEntryException);
    CHECK_THROWS(album.removeTrack("Missing"), NotFoundException);
    CHECK_THROWS(Album("", 1975, fixtures::artist()), InvalidValueException);
    CHECK_THROWS(Album("A", 0, fixtures::artist()), InvalidValueException);
    CHECK_THROWS(Album("A", 1975, nullptr), InvalidValueException);
}

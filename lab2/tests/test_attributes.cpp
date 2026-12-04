#include "audio/album.hpp"
#include "audio/audio_book.hpp"
#include "audio/audio_format.hpp"
#include "audio/audio_player.hpp"
#include "audio/band.hpp"
#include "audio/composer.hpp"
#include "audio/concert.hpp"
#include "audio/equalizer.hpp"
#include "audio/exceptions.hpp"
#include "audio/library.hpp"
#include "audio/license.hpp"
#include "audio/lyrics.hpp"
#include "audio/physical_media.hpp"
#include "audio/playlist.hpp"
#include "audio/podcast_episode.hpp"
#include "audio/producer.hpp"
#include "audio/review.hpp"
#include "audio/smart_playlist.hpp"
#include "audio/storage_device.hpp"
#include "audio/subscription.hpp"
#include "audio/tag.hpp"
#include "fixtures.hpp"
#include "test_framework.hpp"

using namespace audio;

TEST(track_release_year_and_favorite) {
    auto track = fixtures::song();
    track->setReleaseYear(1975);
    track->toggleFavorite();
    CHECK_EQ(track->releaseYear(), 1975);
    CHECK(track->isFavorite());
    track->toggleFavorite();
    CHECK(!track->isFavorite());
    CHECK_THROWS(track->setReleaseYear(0), InvalidValueException);
}

TEST(album_label_and_compilation) {
    Album album("Hits", 1990, fixtures::artist());
    album.changeLabel("EMI");
    album.markCompilation();
    CHECK_EQ(album.label(), "EMI");
    CHECK(album.isCompilation());
    CHECK_THROWS(album.changeLabel(""), InvalidValueException);
}

TEST(playlist_description_and_sharing) {
    Playlist playlist("Mix", fixtures::listener());
    playlist.updateDescription("Road trip");
    playlist.share();
    CHECK_EQ(playlist.description(), "Road trip");
    CHECK(playlist.isShared());
    playlist.unshare();
    CHECK(!playlist.isShared());
}

TEST(library_owner_and_age) {
    Library library("Main");
    library.changeOwner("Masha");
    CHECK_EQ(library.ownerName(), "Masha");
    CHECK_EQ(library.createdYear(), 0);
    CHECK_EQ(library.ageIn(10), 10);
    CHECK_THROWS(library.changeOwner(""), InvalidValueException);
}

TEST(player_shuffle_and_mute) {
    AudioPlayer player("Main");
    player.toggleShuffle();
    player.toggleMute();
    CHECK(player.isShuffle());
    CHECK(player.isMuted());
    player.toggleMute();
    CHECK(!player.isMuted());
}

TEST(artist_biography_and_listeners) {
    auto artist = fixtures::artist();
    artist->updateBiography("Legends");
    artist->addListeners(1000);
    CHECK_EQ(artist->biography(), "Legends");
    CHECK_EQ(artist->monthlyListeners(), 1000);
    CHECK_THROWS(artist->addListeners(0), InvalidValueException);
}

TEST(listener_email_and_premium) {
    auto listener = fixtures::listener();
    listener->changeEmail("m@example.com");
    listener->upgradeToPremium();
    CHECK_EQ(listener->email(), "m@example.com");
    CHECK(listener->isPremium());
    CHECK_THROWS(listener->changeEmail(""), InvalidValueException);
}

TEST(genre_hierarchy_and_origin) {
    Genre genre("Punk", "Fast");
    CHECK(!genre.isSubgenre());
    genre.setParent("Rock");
    genre.setOriginYear(1974);
    CHECK(genre.isSubgenre());
    CHECK_EQ(genre.parentName(), "Rock");
    CHECK_EQ(genre.originYear(), 1974);
    CHECK_THROWS(genre.setOriginYear(0), InvalidValueException);
}

TEST(band_can_disband) {
    Band band("Queen", 1970);
    CHECK(band.isActive());
    band.disband(1991);
    CHECK(!band.isActive());
    CHECK_EQ(band.disbandedYear(), 1991);
    CHECK_EQ(band.country(), "");
    CHECK_THROWS(band.disband(1960), InvalidValueException);
}

TEST(concert_duration_and_cancellation) {
    Concert concert(fixtures::artist(), "Arena", 2030, 10, 25.0);
    concert.extend(90);
    concert.cancel();
    CHECK_EQ(concert.durationMinutes(), 90);
    CHECK(concert.isCancelled());
    CHECK_THROWS(concert.extend(0), InvalidValueException);
}

TEST(subscription_auto_renew_and_trial) {
    Subscription subscription(fixtures::listener(), "basic", 5.0, 2026);
    subscription.enableAutoRenew();
    subscription.startTrial(14);
    CHECK(subscription.isAutoRenew());
    CHECK_EQ(subscription.trialDays(), 14);
    subscription.disableAutoRenew();
    CHECK(!subscription.isAutoRenew());
    CHECK_THROWS(subscription.startTrial(0), InvalidValueException);
}

TEST(license_territory_and_transfer) {
    License license("Masha", "personal", 2030);
    CHECK_EQ(license.territory(), "worldwide");
    license.changeTerritory("EU");
    license.allowTransfer();
    CHECK_EQ(license.territory(), "EU");
    CHECK(license.isTransferable());
    CHECK_THROWS(license.changeTerritory(""), InvalidValueException);
}

TEST(storage_lock_and_serial) {
    StorageDevice device("Phone", 100);
    device.assignSerial("SN-1");
    device.store(10);
    device.lock();
    CHECK(device.isReadOnly());
    CHECK_EQ(device.serialNumber(), "SN-1");
    CHECK_THROWS(device.store(1), DeviceException);
    CHECK_THROWS(device.free(1), DeviceException);
    device.unlock();
    device.free(1);
    CHECK_THROWS(device.assignSerial(""), InvalidValueException);
}

TEST(media_purchase_details) {
    PhysicalMedia media("Disc", "A1");
    media.recordPurchase(9.99, 2001);
    CHECK_NEAR(media.purchasePrice(), 9.99);
    CHECK_EQ(media.purchaseYear(), 2001);
    CHECK_THROWS(media.recordPurchase(-1, 2001), InvalidValueException);
    CHECK_THROWS(media.recordPurchase(1, 0), InvalidValueException);
}

TEST(equalizer_toggle_and_balance) {
    Equalizer equalizer;
    CHECK(equalizer.isEnabled());
    equalizer.toggle();
    equalizer.setBalance(-5);
    CHECK(!equalizer.isEnabled());
    CHECK_EQ(equalizer.balance(), -5);
    CHECK_THROWS(equalizer.setBalance(11), InvalidValueException);
}

TEST(tag_color_and_pin) {
    Tag tag("chill");
    tag.recolor("blue");
    tag.pin();
    CHECK_EQ(tag.color(), "blue");
    CHECK(tag.isPinned());
    CHECK_THROWS(tag.recolor(""), InvalidValueException);
}

TEST(lyrics_author_and_translation) {
    Lyrics lyrics("words", "en");
    lyrics.setAuthor("Mercury");
    lyrics.markTranslated();
    CHECK_EQ(lyrics.author(), "Mercury");
    CHECK(lyrics.isTranslated());
}

TEST(review_votes_and_year) {
    Review review(fixtures::listener(), fixtures::song(), Rating(4));
    review.voteHelpful();
    review.setYear(2024);
    CHECK_EQ(review.helpfulVotes(), 1);
    CHECK_EQ(review.year(), 2024);
    CHECK_THROWS(review.setYear(0), InvalidValueException);
}

TEST(producer_awards_and_label) {
    Producer producer("Rick", 1963, "US", "Def Jam");
    producer.addAward();
    producer.signWithLabel("Columbia");
    CHECK_EQ(producer.awards(), 1);
    CHECK_EQ(producer.label(), "Columbia");
    CHECK_THROWS(producer.signWithLabel(""), InvalidValueException);
}

TEST(composer_style_and_career) {
    Composer composer("Bach", 1685, "DE", "organ");
    composer.changeStyle("baroque");
    composer.setActiveSince(1703);
    CHECK_EQ(composer.style(), "baroque");
    CHECK_EQ(composer.activeSince(), 1703);
    CHECK_THROWS(composer.setActiveSince(0), InvalidValueException);
}

TEST(format_extension) {
    AudioFormat format("mp3", false, 320);
    format.changeExtension(".MP3");
    CHECK(format.hasExtension(".mp3"));
    CHECK(!format.hasExtension(".wav"));
    CHECK_EQ(format.container(), "");
    CHECK_EQ(format.extension(), ".MP3");
    CHECK_THROWS(format.changeExtension(""), InvalidValueException);
}

TEST(podcast_publication) {
    PodcastEpisode episode(fixtures::info(), "Show", "Host", 3);
    episode.publish(2022);
    episode.attachTranscript();
    CHECK_EQ(episode.publishedYear(), 2022);
    CHECK(episode.isTranscriptAvailable());
    CHECK_THROWS(episode.publish(0), InvalidValueException);
}

TEST(audio_book_publisher_and_abridged) {
    AudioBook book(fixtures::info(), "Narrator", 3);
    book.changePublisher("Audible");
    book.markAbridged();
    CHECK_EQ(book.publisher(), "Audible");
    CHECK(book.isAbridged());
}

TEST(smart_playlist_refresh_and_limit) {
    SmartPlaylist smart("Rock", fixtures::listener(), "rock", 300);
    smart.toggleAutoRefresh();
    smart.setTrackLimit(50);
    CHECK(smart.isAutoRefresh());
    CHECK_EQ(smart.trackLimit(), 50);
    CHECK_THROWS(smart.setTrackLimit(0), InvalidValueException);
}

TEST(vinyl_edition_and_weight) {
    VinylRecord record("Abbey", "V1", 33);
    record.markLimited();
    record.setWeight(180);
    CHECK(record.isLimitedEdition());
    CHECK_EQ(record.weightGrams(), 180);
    CHECK_THROWS(record.setWeight(0), InvalidValueException);
}

TEST(disc_number_and_remaster) {
    auto album = std::make_shared<Album>("Opera", 1975, fixtures::artist());
    CompactDisc disc("Opera CD", "A1", album);
    disc.setDiscNumber(2);
    disc.markRemastered();
    CHECK_EQ(disc.discNumber(), 2);
    CHECK(disc.isRemastered());
    CHECK_THROWS(disc.setDiscNumber(0), InvalidValueException);
}

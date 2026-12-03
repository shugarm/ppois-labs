#include "audio/audio_player.hpp"
#include "audio/equalizer.hpp"
#include "audio/exceptions.hpp"
#include "audio/physical_media.hpp"
#include "audio/storage_device.hpp"
#include "fixtures.hpp"
#include "test_framework.hpp"

using namespace audio;

TEST(media_wears_out) {
    PhysicalMedia media("Disc", "A1");
    CHECK(media.isPlayable());
    for (int index = 0; index < 7; ++index) {
        media.wear();
    }
    CHECK(!media.isPlayable());
    for (int index = 0; index < 10; ++index) {
        media.wear();
    }
    CHECK_EQ(media.wearLevel(), 100);
}

TEST(media_moves_and_describes) {
    PhysicalMedia media("Disc", "A1");
    media.moveTo("B2");
    CHECK_EQ(media.shelfCode(), "B2");
    CHECK_EQ(media.label(), "Disc");
    CHECK_EQ(media.describe(), "Disc [B2]");
    CHECK_THROWS(media.moveTo(""), InvalidValueException);
    CHECK_THROWS(PhysicalMedia("", "A"), InvalidValueException);
    CHECK_THROWS(PhysicalMedia("D", ""), InvalidValueException);
}

TEST(compact_disc_checks_capacity) {
    auto album = std::make_shared<Album>("Opera", 1975, fixtures::artist());
    album->addTrack(fixtures::song("One", 1200));
    CompactDisc disc("Opera CD", "A1", album);
    CHECK(disc.fitsOnDisc());
    CHECK_EQ(disc.freeMinutes(), 60);
    CHECK_EQ(disc.describe(), "CD Opera CD [A1]");
    CHECK_EQ(disc.album()->title(), "Opera");
    album->addTrack(fixtures::song("Two", 6000));
    CHECK(!disc.fitsOnDisc());
    CHECK_THROWS(CompactDisc("CD", "A1", nullptr), InvalidValueException);
}

TEST(vinyl_speed) {
    VinylRecord record("Abbey", "V1", 33);
    CHECK(record.isLongPlay());
    record.changeSpeed(45);
    CHECK(!record.isLongPlay());
    CHECK_EQ(record.rpm(), 45);
    CHECK_EQ(record.describe(), "Vinyl Abbey [V1]");
    CHECK_THROWS(record.changeSpeed(0), InvalidValueException);
    CHECK_THROWS(VinylRecord("A", "V", 0), InvalidValueException);
}

TEST(storage_tracks_usage) {
    StorageDevice device("Phone", 100);
    device.store(25);
    CHECK_NEAR(device.freeMb(), 75);
    CHECK_NEAR(device.usagePercent(), 25);
    CHECK(!device.isFull());
    device.free(5);
    CHECK_NEAR(device.usedMb(), 20);
    CHECK_EQ(device.name(), "Phone");
    CHECK_NEAR(device.capacityMb(), 100);
    device.store(80);
    CHECK(device.isFull());
}

TEST(storage_rejects_bad_operations) {
    StorageDevice device("Phone", 100);
    CHECK_THROWS(device.store(101), StorageCapacityException);
    CHECK_THROWS(device.store(0), InvalidValueException);
    CHECK_THROWS(device.free(1), StorageCapacityException);
    CHECK_THROWS(device.free(0), InvalidValueException);
    CHECK_THROWS(StorageDevice("", 10), InvalidValueException);
    CHECK_THROWS(StorageDevice("D", 0), InvalidValueException);
}

TEST(equalizer_presets) {
    Equalizer equalizer;
    CHECK(equalizer.isFlat());
    equalizer.applyPreset("bass");
    CHECK_EQ(equalizer.bass(), 8);
    CHECK_EQ(equalizer.preset(), "bass");
    equalizer.applyPreset("rock");
    CHECK_EQ(equalizer.treble(), 5);
    CHECK_EQ(equalizer.mid(), -1);
    equalizer.applyPreset("flat");
    CHECK(equalizer.isFlat());
    CHECK_THROWS(equalizer.applyPreset("jazz"), NotFoundException);
}

TEST(equalizer_custom_bands) {
    Equalizer equalizer;
    equalizer.setBands(1, 2, 3);
    CHECK_EQ(equalizer.preset(), "custom");
    CHECK(!equalizer.isFlat());
    equalizer.reset();
    CHECK(equalizer.isFlat());
    CHECK_THROWS(equalizer.setBands(13, 0, 0), InvalidValueException);
    CHECK_THROWS(equalizer.setBands(0, -13, 0), InvalidValueException);
    CHECK_THROWS(equalizer.setBands(0, 0, 13), InvalidValueException);
}

TEST(player_plays_and_pauses) {
    AudioPlayer player("Main");
    CHECK_THROWS(player.play(), PlaybackException);
    CHECK_THROWS(player.pause(), PlaybackException);
    player.queue().enqueue(fixtures::song("One"));
    CHECK_EQ(player.play()->title(), "One");
    CHECK(player.isPlaying());
    CHECK_EQ(player.queue().current()->playCount(), 1);
    player.pause();
    CHECK(player.state() == PlayerState::Paused);
    player.stop();
    CHECK(player.state() == PlayerState::Stopped);
    CHECK_EQ(player.name(), "Main");
    player.equalizer().applyPreset("bass");
    CHECK_EQ(player.equalizer().bass(), 8);
}

TEST(player_controls_volume) {
    AudioPlayer player("Main");
    CHECK_EQ(player.volume(), 50);
    player.volumeUp();
    CHECK_EQ(player.volume(), 60);
    player.volumeDown();
    player.volumeDown();
    CHECK_EQ(player.volume(), 40);
    player.setVolume(95);
    player.volumeUp();
    CHECK_EQ(player.volume(), 100);
    player.setVolume(5);
    player.volumeDown();
    CHECK_EQ(player.volume(), 0);
    CHECK_THROWS(player.setVolume(101), InvalidValueException);
    CHECK_THROWS(AudioPlayer(""), InvalidValueException);
}

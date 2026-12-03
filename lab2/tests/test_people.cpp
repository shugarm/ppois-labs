#include "audio/band.hpp"
#include "audio/composer.hpp"
#include "audio/exceptions.hpp"
#include "audio/producer.hpp"
#include "fixtures.hpp"
#include "test_framework.hpp"

using namespace audio;

TEST(person_computes_age_and_adulthood) {
    Person person("Anna", 2000, "BY");
    CHECK_EQ(person.ageIn(2020), 20);
    CHECK(person.isAdultIn(2020));
    CHECK(!person.isAdultIn(2010));
}

TEST(person_rejects_invalid_data) {
    CHECK_THROWS(Person("", 2000, "BY"), InvalidValueException);
    CHECK_THROWS(Person("Anna", 0, "BY"), InvalidValueException);
}

TEST(person_relocates_and_describes) {
    Person person("Anna", 2000, "BY");
    person.relocate("PL");
    CHECK_EQ(person.country(), "PL");
    CHECK_EQ(person.describe(), "Anna (PL)");
    CHECK_EQ(person.birthYear(), 2000);
    CHECK_THROWS(person.relocate(""), InvalidValueException);
}

TEST(artist_tracks_albums_and_stage_name) {
    auto artist = fixtures::artist();
    artist->releaseAlbum();
    CHECK_EQ(artist->albumsReleased(), 1);
    CHECK(artist->isKnownAs("queen"));
    artist->changeStageName("Mercury");
    CHECK_EQ(artist->stageName(), "Mercury");
    CHECK_EQ(artist->describe(), "Mercury / Freddie (UK)");
    CHECK_THROWS(artist->changeStageName(""), InvalidValueException);
    CHECK_THROWS(Artist("A", 1990, "UK", ""), InvalidValueException);
}

TEST(composer_becomes_prolific) {
    Composer composer("Bach", 1685, "DE", "organ");
    CHECK(!composer.isProlific());
    for (int index = 0; index < 20; ++index) {
        composer.addWork();
    }
    CHECK(composer.isProlific());
    composer.changeInstrument("piano");
    CHECK_EQ(composer.instrument(), "piano");
    CHECK_EQ(composer.worksCount(), 20);
    CHECK_THROWS(composer.changeInstrument(""), InvalidValueException);
    CHECK_THROWS(Composer("B", 1685, "DE", ""), InvalidValueException);
}

TEST(producer_changes_studio) {
    Producer producer("Rick", 1963, "US", "Def Jam");
    producer.produceTrack();
    CHECK_EQ(producer.producedTracks(), 1);
    producer.moveToStudio("Abbey Road");
    CHECK_EQ(producer.studio(), "Abbey Road");
    CHECK_EQ(producer.describe(), "Rick (US) @ Abbey Road");
    CHECK_THROWS(producer.moveToStudio(""), InvalidValueException);
    CHECK_THROWS(Producer("R", 1963, "US", ""), InvalidValueException);
}

TEST(listener_accumulates_listening_time) {
    auto listener = fixtures::listener();
    listener->addListening(100);
    CHECK_EQ(listener->listenedMinutes(), 100);
    CHECK(!listener->isHeavyListener());
    listener->addListening(6000);
    CHECK(listener->isHeavyListener());
    listener->changeFavoriteGenre("Jazz");
    CHECK_EQ(listener->favoriteGenre(), "Jazz");
    CHECK_THROWS(listener->addListening(0), InvalidValueException);
    CHECK_THROWS(listener->changeFavoriteGenre(""), InvalidValueException);
}

TEST(band_manages_members) {
    Band band("Queen", 1970);
    band.addMember(fixtures::artist("Freddie"));
    band.addMember(fixtures::artist("Brian"));
    CHECK_EQ(band.memberCount(), 2);
    CHECK(band.hasMember("brian"));
    CHECK_EQ(band.yearsActive(2000), 30);
    CHECK_EQ(band.name(), "Queen");
    CHECK_EQ(band.formedYear(), 1970);
    CHECK_EQ(band.members().size(), 2u);
    band.removeMember("Brian");
    CHECK(!band.hasMember("Brian"));
}

TEST(band_rejects_bad_members) {
    Band band("Queen", 1970);
    band.addMember(fixtures::artist("Freddie"));
    CHECK_THROWS(band.addMember(nullptr), InvalidValueException);
    CHECK_THROWS(band.addMember(fixtures::artist("Freddie")), DuplicateEntryException);
    CHECK_THROWS(band.removeMember("Nobody"), NotFoundException);
    CHECK_THROWS(Band("", 1970), InvalidValueException);
    CHECK_THROWS(Band("Queen", 0), InvalidValueException);
}

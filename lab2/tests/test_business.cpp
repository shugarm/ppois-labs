#include "audio/concert.hpp"
#include "audio/exceptions.hpp"
#include "audio/license.hpp"
#include "audio/review.hpp"
#include "audio/subscription.hpp"
#include "fixtures.hpp"
#include "test_framework.hpp"

using namespace audio;

TEST(license_validity_and_renewal) {
    License license("Masha", "personal", 2025);
    CHECK(license.isValidIn(2025));
    CHECK(!license.isValidIn(2026));
    CHECK_THROWS(license.requireValid(2030), LicenseException);
    license.requireValid(2024);
    license.renew(2030);
    CHECK_EQ(license.expiryYear(), 2030);
    CHECK_EQ(license.holder(), "Masha");
    CHECK_EQ(license.type(), "personal");
    CHECK_THROWS(license.renew(2030), LicenseException);
    CHECK_THROWS(License("", "t", 1), InvalidValueException);
    CHECK_THROWS(License("h", "", 1), InvalidValueException);
    CHECK_THROWS(License("h", "t", 0), InvalidValueException);
}

TEST(subscription_costs_and_status) {
    Subscription subscription(fixtures::listener(), "basic", 5.0, 2026);
    CHECK_NEAR(subscription.costFor(3), 15.0);
    CHECK(subscription.isActiveIn(2026));
    CHECK(!subscription.isActiveIn(2027));
    subscription.upgrade("premium", 10.0);
    CHECK_EQ(subscription.plan(), "premium");
    CHECK_NEAR(subscription.monthlyPrice(), 10.0);
    CHECK_EQ(subscription.expiryYear(), 2026);
    CHECK_EQ(subscription.listener()->name(), "Masha");
    subscription.cancel();
    CHECK(subscription.isCancelled());
    CHECK(!subscription.isActiveIn(2026));
}

TEST(subscription_rejects_bad_input) {
    Subscription subscription(fixtures::listener(), "basic", 5.0, 2026);
    CHECK_THROWS(subscription.costFor(0), InvalidValueException);
    CHECK_THROWS(subscription.upgrade("", 1.0), InvalidValueException);
    CHECK_THROWS(subscription.upgrade("p", -1.0), InvalidValueException);
    CHECK_THROWS(Subscription(nullptr, "basic", 5.0, 2026), InvalidValueException);
    CHECK_THROWS(Subscription(fixtures::listener(), "", 5.0, 2026), InvalidValueException);
    CHECK_THROWS(Subscription(fixtures::listener(), "basic", -5.0, 2026), InvalidValueException);
}

TEST(concert_sells_tickets) {
    Concert concert(fixtures::artist(), "Arena", 2030, 10, 25.0);
    CHECK_NEAR(concert.sellTickets(4), 100.0);
    CHECK_EQ(concert.ticketsAvailable(), 6);
    CHECK(!concert.isSoldOut());
    CHECK(concert.isUpcoming(2030));
    CHECK(!concert.isUpcoming(2031));
    concert.changeVenue("Stadium");
    CHECK_EQ(concert.venue(), "Stadium");
    CHECK_EQ(concert.year(), 2030);
    CHECK_NEAR(concert.ticketPrice(), 25.0);
    CHECK_EQ(concert.artist()->stageName(), "Queen");
    concert.sellTickets(6);
    CHECK(concert.isSoldOut());
}

TEST(concert_rejects_bad_operations) {
    Concert concert(fixtures::artist(), "Arena", 2030, 2, 25.0);
    CHECK_THROWS(concert.sellTickets(3), SoldOutException);
    CHECK_THROWS(concert.sellTickets(0), InvalidValueException);
    CHECK_THROWS(concert.changeVenue(""), InvalidValueException);
    CHECK_THROWS(Concert(nullptr, "A", 1, 1, 1.0), InvalidValueException);
    CHECK_THROWS(Concert(fixtures::artist(), "", 1, 1, 1.0), InvalidValueException);
    CHECK_THROWS(Concert(fixtures::artist(), "A", 1, -1, 1.0), InvalidValueException);
    CHECK_THROWS(Concert(fixtures::artist(), "A", 1, 1, -1.0), InvalidValueException);
}

TEST(review_summarises_rating) {
    Review review(fixtures::listener(), fixtures::song(), Rating(5, "wow"));
    CHECK(review.isPositive());
    CHECK_EQ(review.summary(), "Masha rated \"Bohemian\" 5/5");
    review.edit(2, "meh");
    CHECK(!review.isPositive());
    CHECK_EQ(review.rating().comment(), "meh");
    CHECK_EQ(review.author()->name(), "Masha");
    CHECK_EQ(review.track()->title(), "Bohemian");
    CHECK_THROWS(review.edit(7, ""), InvalidRatingException);
    CHECK_THROWS(Review(nullptr, fixtures::song(), Rating(3)), InvalidValueException);
    CHECK_THROWS(Review(fixtures::listener(), nullptr, Rating(3)), InvalidValueException);
}

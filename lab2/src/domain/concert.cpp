#include "audio/concert.hpp"

#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

Concert::Concert(std::shared_ptr<Artist> artist, std::string venue, int year, int ticketsAvailable, double ticketPrice)
    : artist_(std::move(artist)),
      venue_(std::move(venue)),
      year_(year),
      ticketsAvailable_(ticketsAvailable),
      ticketPrice_(ticketPrice) {
    if (!artist_) {
        throw InvalidValueException("artist must not be null");
    }
    requireNonEmpty(venue_, "venue");
    requireNonNegative(ticketsAvailable_, "tickets");
    requireNonNegative(ticketPrice_, "ticket price");
}

double Concert::sellTickets(int count) {
    requirePositive(count, "ticket count");
    if (count > ticketsAvailable_) {
        throw SoldOutException("not enough tickets for " + venue_);
    }
    ticketsAvailable_ -= count;
    return count * ticketPrice_;
}

bool Concert::isSoldOut() const { return ticketsAvailable_ == 0; }

bool Concert::isUpcoming(int currentYear) const { return year_ >= currentYear; }

void Concert::changeVenue(const std::string& newVenue) {
    requireNonEmpty(newVenue, "venue");
    venue_ = newVenue;
}

void Concert::extend(int minutes) {
    requirePositive(minutes, "minutes");
    durationMinutes_ += minutes;
}

void Concert::cancel() { cancelled_ = true; }

}  // namespace audio

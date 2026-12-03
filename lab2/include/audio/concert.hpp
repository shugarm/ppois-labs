#pragma once

#include <memory>
#include <string>

#include "audio/artist.hpp"

namespace audio {

class Concert {
public:
    Concert(std::shared_ptr<Artist> artist, std::string venue, int year, int ticketsAvailable, double ticketPrice);

    const std::shared_ptr<Artist>& artist() const { return artist_; }
    const std::string& venue() const { return venue_; }
    int year() const { return year_; }
    int ticketsAvailable() const { return ticketsAvailable_; }
    double ticketPrice() const { return ticketPrice_; }

    double sellTickets(int count);
    bool isSoldOut() const;
    bool isUpcoming(int currentYear) const;
    void changeVenue(const std::string& newVenue);

    int durationMinutes() const { return durationMinutes_; }
    bool isCancelled() const { return cancelled_; }
    void extend(int minutes);
    void cancel();

private:
    int durationMinutes_ = 0;
    bool cancelled_ = false;
    std::shared_ptr<Artist> artist_;
    std::string venue_;
    int year_;
    int ticketsAvailable_;
    double ticketPrice_;
};

}  // namespace audio

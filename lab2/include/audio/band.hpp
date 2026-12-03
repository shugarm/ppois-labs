#pragma once

#include <memory>
#include <string>
#include <vector>

#include "audio/artist.hpp"

namespace audio {

class Band {
public:
    Band(std::string name, int formedYear);

    const std::string& name() const { return name_; }
    int formedYear() const { return formedYear_; }
    const std::vector<std::shared_ptr<Artist>>& members() const { return members_; }

    void addMember(const std::shared_ptr<Artist>& artist);
    void removeMember(const std::string& stageName);
    bool hasMember(const std::string& stageName) const;
    int memberCount() const;
    int yearsActive(int currentYear) const;

    const std::string& country() const { return country_; }
    int disbandedYear() const { return disbandedYear_; }
    void disband(int year);
    bool isActive() const;

private:
    std::string country_ = "";
    int disbandedYear_ = 0;
    std::string name_;
    int formedYear_;
    std::vector<std::shared_ptr<Artist>> members_;
};

}  // namespace audio

#pragma once

#include <string>

namespace audio {

class Genre {
public:
    Genre(std::string name, std::string description);

    const std::string& name() const { return name_; }
    const std::string& description() const { return description_; }
    int popularity() const { return popularity_; }

    void increasePopularity(int points);
    bool isMainstream() const;
    bool matches(const std::string& title) const;
    void updateDescription(const std::string& text);

    const std::string& parentName() const { return parentName_; }
    int originYear() const { return originYear_; }
    void setParent(const std::string& parent);
    bool isSubgenre() const;
    void setOriginYear(int year);

private:
    std::string parentName_ = "";
    int originYear_ = 0;
    std::string name_;
    std::string description_;
    int popularity_ = 0;
};

}  // namespace audio

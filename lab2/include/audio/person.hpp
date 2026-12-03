#pragma once

#include <string>

namespace audio {

class Person {
public:
    Person(std::string name, int birthYear, std::string country);
    virtual ~Person() = default;

    const std::string& name() const { return name_; }
    int birthYear() const { return birthYear_; }
    const std::string& country() const { return country_; }

    int ageIn(int year) const;
    bool isAdultIn(int year) const;
    void relocate(const std::string& newCountry);
    virtual std::string describe() const;

private:
    std::string name_;
    int birthYear_;
    std::string country_;
};

}  // namespace audio

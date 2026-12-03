#pragma once

#include <string>

namespace audio {

class License {
public:
    License(std::string holder, std::string type, int expiryYear);

    const std::string& holder() const { return holder_; }
    const std::string& type() const { return type_; }
    int expiryYear() const { return expiryYear_; }

    bool isValidIn(int year) const;
    void requireValid(int year) const;
    void renew(int newExpiryYear);

    const std::string& territory() const { return territory_; }
    bool isTransferable() const { return transferable_; }
    void changeTerritory(const std::string& newTerritory);
    void allowTransfer();

private:
    std::string territory_ = "worldwide";
    bool transferable_ = false;
    std::string holder_;
    std::string type_;
    int expiryYear_;
};

}  // namespace audio

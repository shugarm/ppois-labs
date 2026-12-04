#pragma once

#include <memory>
#include <string>

#include "audio/album.hpp"

namespace audio {

class PhysicalMedia {
public:
    PhysicalMedia(std::string label, std::string shelfCode);
    virtual ~PhysicalMedia() = default;

    const std::string& label() const { return label_; }
    const std::string& shelfCode() const { return shelfCode_; }
    int wearLevel() const { return wearLevel_; }

    void wear();
    void moveTo(const std::string& newShelfCode);
    bool isPlayable() const;
    virtual std::string describe() const;

    double purchasePrice() const { return purchasePrice_; }
    int purchaseYear() const { return purchaseYear_; }
    void recordPurchase(double price, int year);

private:
    double purchasePrice_ = 0;
    int purchaseYear_ = 0;
    std::string label_;
    std::string shelfCode_;
    int wearLevel_ = 0;
};

class CompactDisc : public PhysicalMedia {
public:
    CompactDisc(std::string label, std::string shelfCode, std::shared_ptr<Album> album);

    const std::shared_ptr<Album>& album() const { return album_; }

    bool fitsOnDisc() const;
    int freeMinutes() const;
    std::string describe() const override;

    int discNumber() const { return discNumber_; }
    bool isRemastered() const { return remastered_; }
    void setDiscNumber(int number);
    void markRemastered();

private:
    int discNumber_ = 1;
    bool remastered_ = false;
    std::shared_ptr<Album> album_;
};

class VinylRecord : public PhysicalMedia {
public:
    VinylRecord(std::string label, std::string shelfCode, int rpm);

    int rpm() const { return rpm_; }

    bool isLongPlay() const;
    void changeSpeed(int newRpm);
    std::string describe() const override;

    bool isLimitedEdition() const { return limitedEdition_; }
    int weightGrams() const { return weightGrams_; }
    void markLimited();
    void setWeight(int grams);

private:
    bool limitedEdition_ = false;
    int weightGrams_ = 0;
    int rpm_;
};

}  // namespace audio

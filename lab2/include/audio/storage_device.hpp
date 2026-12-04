#pragma once

#include <string>

namespace audio {

class StorageDevice {
public:
    StorageDevice(std::string name, double capacityMb);

    const std::string& name() const { return name_; }
    double capacityMb() const { return capacityMb_; }
    double usedMb() const { return usedMb_; }

    void store(double megabytes);
    void free(double megabytes);
    double freeMb() const;
    double usagePercent() const;
    bool isFull() const;

    bool isReadOnly() const { return readOnly_; }
    const std::string& serialNumber() const { return serialNumber_; }
    void lock();
    void unlock();
    void assignSerial(const std::string& serial);

private:
    void requireWritable() const;
    bool readOnly_ = false;
    std::string serialNumber_ = "";
    std::string name_;
    double capacityMb_;
    double usedMb_ = 0;
};

}  // namespace audio

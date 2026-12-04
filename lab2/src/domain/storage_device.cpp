#include "audio/storage_device.hpp"

#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

namespace {
constexpr double kPercent = 100.0;
}

StorageDevice::StorageDevice(std::string name, double capacityMb) : name_(std::move(name)), capacityMb_(capacityMb) {
    requireNonEmpty(name_, "device name");
    requirePositive(capacityMb_, "capacity");
}

void StorageDevice::requireWritable() const {
    if (readOnly_) {
        throw DeviceException(name_ + " is read-only");
    }
}

void StorageDevice::store(double megabytes) {
    requireWritable();
    requirePositive(megabytes, "size");
    if (megabytes > freeMb()) {
        throw StorageCapacityException("not enough space on " + name_);
    }
    usedMb_ += megabytes;
}

void StorageDevice::free(double megabytes) {
    requireWritable();
    requirePositive(megabytes, "size");
    if (megabytes > usedMb_) {
        throw StorageCapacityException("cannot free more than used on " + name_);
    }
    usedMb_ -= megabytes;
}

double StorageDevice::freeMb() const { return capacityMb_ - usedMb_; }

double StorageDevice::usagePercent() const { return kPercent * usedMb_ / capacityMb_; }

bool StorageDevice::isFull() const { return freeMb() <= 0; }

void StorageDevice::lock() { readOnly_ = true; }

void StorageDevice::unlock() { readOnly_ = false; }

void StorageDevice::assignSerial(const std::string& serial) {
    requireNonEmpty(serial, "serial number");
    serialNumber_ = serial;
}

}  // namespace audio

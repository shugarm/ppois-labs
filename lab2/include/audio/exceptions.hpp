#pragma once

#include <stdexcept>
#include <string>

namespace audio {

class AudioException : public std::runtime_error {
public:
    explicit AudioException(const std::string& message) : std::runtime_error(message) {}
};

class InvalidValueException : public AudioException {
public:
    using AudioException::AudioException;
};

class InvalidDurationException : public InvalidValueException {
public:
    using InvalidValueException::InvalidValueException;
};

class InvalidRatingException : public InvalidValueException {
public:
    using InvalidValueException::InvalidValueException;
};

class InvalidFormatException : public InvalidValueException {
public:
    using InvalidValueException::InvalidValueException;
};

class DuplicateEntryException : public AudioException {
public:
    using AudioException::AudioException;
};

class NotFoundException : public AudioException {
public:
    using AudioException::AudioException;
};

class EmptyCollectionException : public AudioException {
public:
    using AudioException::AudioException;
};

class PlaylistException : public AudioException {
public:
    using AudioException::AudioException;
};

class PlaybackException : public AudioException {
public:
    using AudioException::AudioException;
};

class StorageCapacityException : public AudioException {
public:
    using AudioException::AudioException;
};

class LicenseException : public AudioException {
public:
    using AudioException::AudioException;
};

class DeviceException : public AudioException {
public:
    using AudioException::AudioException;
};

class SoldOutException : public AudioException {
public:
    using AudioException::AudioException;
};

class ImportException : public AudioException {
public:
    using AudioException::AudioException;
};

}  // namespace audio

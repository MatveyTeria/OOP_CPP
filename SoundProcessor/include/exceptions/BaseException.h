#pragma once

#include <stdexcept>
#include <string>

class SoundProcessorException : public std::runtime_error {
public:
    explicit SoundProcessorException(const std::string& message)
        : std::runtime_error(message) {}

    virtual int exit_code() const noexcept = 0;

    virtual ~SoundProcessorException() = default;
};


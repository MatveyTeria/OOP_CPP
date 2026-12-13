#pragma once

#include <stdexcept>
#include <string>
#include "BaseException.h"

class CommandLineException final : public SoundProcessorException {
public:
    using SoundProcessorException::SoundProcessorException;

    int exit_code() const noexcept override {
        return 1;
    }
};

class FileException final : public SoundProcessorException {
public:
    FileException(
        const std::string& filename,
        const std::string& operation
    )
        : SoundProcessorException(
            "Cannot " + operation +
            " file '" + filename + "'"
        ) {}


    int exit_code() const noexcept override {
        return 2;
    }
};

class WavFormatException final : public SoundProcessorException {
public:
    WavFormatException(
        const std::string& filename,
        const std::string& reason
    )
        : SoundProcessorException(
            "Unsupported WAV format in '" +
            filename + "': " + reason
        ) {}

    int exit_code() const noexcept override {
        return 3;
    }
};

class ConfigException final : public SoundProcessorException {
public:
    ConfigException(
        const std::string& filename,
        size_t line,
        const std::string& reason
    ) : SoundProcessorException(
            filename + ":" + std::to_string(line) +
            ": " + reason) {}

    int exit_code() const noexcept override {
        return 4;
    }
};

class ConverterException final : public SoundProcessorException {
public:
    using SoundProcessorException::SoundProcessorException;

    int exit_code() const noexcept override {
        return 5;
    }
};

class ProcessingException final : public SoundProcessorException {
public:
    using SoundProcessorException::SoundProcessorException;

    int exit_code() const noexcept override {
        return 6;
    }
};
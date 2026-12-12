#pragma once

#include "audio/IAudioStream.h"

#include <array>
#include <cstdint>
#include <memory>

class MuteConverter final : public IAudioStream {
public:
    MuteConverter(
        std::unique_ptr<IAudioStream> input,
        double start_seconds,
        double end_seconds
    );

    std::size_t read(Sample* buffer, std::size_t count) override;

private:
    std::unique_ptr<IAudioStream> input_;

    std::uint64_t start_sample_;
    std::uint64_t end_sample_;
    std::uint64_t position_ = 0;
};


class MixConverter final : public IAudioStream {
public:
    MixConverter(
        std::unique_ptr<IAudioStream> main_input,
        std::unique_ptr<IAudioStream> additional_input,
        double position_seconds
    );

    std::size_t read(Sample* buffer, std::size_t count) override;

private:
    static constexpr std::size_t BUFFER_SIZE = 4096;

    std::unique_ptr<IAudioStream> main_input_;
    std::unique_ptr<IAudioStream> additional_input_;

    std::uint64_t position_sample_;
    std::uint64_t main_position_ = 0;

    std::array<Sample, BUFFER_SIZE> additional_buffer_{};

    std::size_t read_additional(
        Sample* buffer,
        std::size_t count
    );
};


class GainConverter final : public IAudioStream {
public:
    GainConverter(
        std::unique_ptr<IAudioStream> input,
        double coefficient
    );

    std::size_t read(Sample* buffer, std::size_t count) override;

private:
    std::unique_ptr<IAudioStream> input_;
    double coefficient_;
};
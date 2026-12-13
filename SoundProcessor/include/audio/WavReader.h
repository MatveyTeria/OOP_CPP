#pragma once

#include "IAudioStream.h"

#include <array>
#include <cstdint>
#include <fstream>
#include <string>

class WavReader : public IAudioStream {
public:
    static constexpr uint32_t SAMPLE_RATE = 44100;
    static constexpr uint16_t CHANNELS = 1;
    static constexpr uint16_t BITS_PER_SAMPLE = 16;

    explicit WavReader(const std::string& filename);

    size_t read(Sample* buffer, size_t count) override;

private:
    static constexpr size_t BUFFER_SIZE = 4096;

    std::string filename_;
    std::ifstream file_;

    uint64_t remaining_samples_ = 0;

    // Внутренний буфер для чтения байтов из WAV.
    std::array<uint8_t, BUFFER_SIZE * 2> raw_buffer_{};

    void parse_header();
};
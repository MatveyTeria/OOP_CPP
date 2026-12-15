#pragma once

#include "audio/IAudioStream.h"

#include <cstdint>
#include <fstream>
#include <string>

class WavWriter {
public:
    explicit WavWriter(const std::string& filename);

    void write(IAudioStream& input);

private:
    static constexpr std::uint32_t SAMPLE_RATE = 44100;
    static constexpr std::uint16_t CHANNELS = 1;
    static constexpr std::uint16_t BITS_PER_SAMPLE = 16;
    static constexpr std::uint16_t BLOCK_ALIGN = 2;
    static constexpr std::uint32_t BYTE_RATE =
        SAMPLE_RATE * BLOCK_ALIGN;

    static constexpr std::size_t BUFFER_SIZE = 4096;

    static constexpr std::uint64_t MAX_DATA_SIZE =
        (UINT32_MAX - 36u) & ~std::uint64_t(1);

    std::string filename_;
    std::ofstream file_;

    std::uint64_t samples_written_ = 0;
    bool finalized_ = false;

    void write_header(std::uint32_t data_size);
    void write_samples(const Sample* samples, std::size_t count);
    void finalize();
};
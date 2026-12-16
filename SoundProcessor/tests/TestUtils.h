#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>

#include "audio/IAudioStream.h"

namespace TestUtils {

inline std::filesystem::path temp_file(const std::string& name) {
    return std::filesystem::temp_directory_path() / name;
}

inline void write_u16(std::ofstream& file, std::uint16_t value) {
    file.put(static_cast<char>(value & 0xFF));
    file.put(static_cast<char>((value >> 8) & 0xFF));
}

inline void write_u32(std::ofstream& file, std::uint32_t value) {
    file.put(static_cast<char>(value & 0xFF));
    file.put(static_cast<char>((value >> 8) & 0xFF));
    file.put(static_cast<char>((value >> 16) & 0xFF));
    file.put(static_cast<char>((value >> 24) & 0xFF));
}

// Создаёт небольшой WAV-файл с заданными сэмплами.
// format_code = 1 означает обычный PCM.
inline void create_wav(
    const std::filesystem::path& path,
    const std::vector<Sample>& samples,
    std::uint16_t format_code = 1
) {
    std::ofstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot create test WAV file");
    }

    const std::uint32_t data_size =
        static_cast<std::uint32_t>(samples.size() * 2);

    file.write("RIFF", 4);
    write_u32(file, 36 + data_size);
    file.write("WAVE", 4);

    file.write("fmt ", 4);
    write_u32(file, 16);
    write_u16(file, format_code);
    write_u16(file, 1);       // Mono
    write_u32(file, 44100);   // Sample rate
    write_u32(file, 88200);   // Byte rate
    write_u16(file, 2);       // Block align
    write_u16(file, 16);      // Bits per sample

    file.write("data", 4);
    write_u32(file, data_size);

    for (Sample sample : samples) {
        write_u16(file, static_cast<std::uint16_t>(sample));
    }
}

// Простой поток для тестирования WavWriter.
class VectorStream : public IAudioStream {
public:
    explicit VectorStream(std::vector<Sample> samples)
        : samples_(std::move(samples)) {}

    std::size_t read(Sample* buffer, std::size_t count) override {
        if (count == 0) {
            return 0;
        }

        if (buffer == nullptr) {
            throw std::invalid_argument("Null buffer");
        }

        const std::size_t remaining = samples_.size() - position_;
        const std::size_t amount = std::min(count, remaining);

        for (std::size_t i = 0; i < amount; ++i) {
            buffer[i] = samples_[position_ + i];
        }

        position_ += amount;
        return amount;
    }

private:
    std::vector<Sample> samples_;
    std::size_t position_ = 0;
};

} // namespace TestUtils

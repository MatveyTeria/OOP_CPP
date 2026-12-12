#include "audio/WavReader.h"

#include "exceptions/Exceptions.h"

#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>

namespace {

// Читает ровно count байтов.
// Если файл неожиданно закончился, считаем его повреждённым.
void read_exact(
    std::ifstream& file,
    uint8_t* buffer,
    size_t count,
    const std::string& filename
) {
    file.read(
        reinterpret_cast<char*>(buffer),
        static_cast<std::streamsize>(count)
    );

    if (file.gcount() != static_cast<std::streamsize>(count)) {
        throw WavFormatException(
            filename,
            "Unexpected end of file"
        );
    }
}

// Читает uint16_t в формате little-endian.
uint16_t read_u16(
    std::ifstream& file,
    const std::string& filename
) {
    std::array<uint8_t, 2> bytes{};

    read_exact(file, bytes.data(), bytes.size(), filename);

    return static_cast<uint16_t>(
        bytes[0] |
        (static_cast<uint16_t>(bytes[1]) << 8)
    );
}

// Читает uint32_t в формате little-endian.
uint32_t read_u32(
    std::ifstream& file,
    const std::string& filename
) {
    std::array<uint8_t, 4> bytes{};

    read_exact(file, bytes.data(), bytes.size(), filename);

    return
        static_cast<uint32_t>(bytes[0]) |
        (static_cast<uint32_t>(bytes[1]) << 8) |
        (static_cast<uint32_t>(bytes[2]) << 16) |
        (static_cast<uint32_t>(bytes[3]) << 24);
}

// Проверяет идентификатор чанка.
bool is_chunk(
    const std::array<uint8_t, 4>& id,
    const char* expected
) {
    return
        id[0] == expected[0] &&
        id[1] == expected[1] &&
        id[2] == expected[2] &&
        id[3] == expected[3];
}

} // namespace

WavReader::WavReader(const std::string& filename)
    : filename_(filename),
      file_(filename, std::ios::binary) {

    if (!file_.is_open()) {
        throw FileException(filename_, "open");
    }

    parse_header();
}

void WavReader::parse_header() {
    file_.seekg(0, std::ios::end);

    const std::streampos file_end = file_.tellg();

    if (file_end < 0) {
        throw FileException(filename_, "read");
    }

    const uint64_t physical_size =
        static_cast<uint64_t>(
            static_cast<std::streamoff>(file_end)
        );

    if (physical_size < 12) {
        throw WavFormatException(
            filename_,
            "File is too small to contain RIFF header"
        );
    }

    file_.seekg(0, std::ios::beg);

    std::array<uint8_t, 4> id{};

    read_exact(file_, id.data(), 4, filename_);

    if (!is_chunk(id, "RIFF")) {
        throw WavFormatException(
            filename_,
            "Missing RIFF signature"
        );
    }

    const uint32_t riff_size = read_u32(file_, filename_);

    read_exact(file_, id.data(), 4, filename_);
 
    if (!is_chunk(id, "WAVE")) {
        throw WavFormatException(
            filename_,
            "Missing WAVE signature"
        );
    }

    const uint64_t riff_end = 8ULL + riff_size;

    if (riff_size < 4 || riff_end > physical_size) {
        throw WavFormatException(
            filename_,
            "Invalid RIFF size"
        );
    }

    bool has_fmt = false;
    bool has_data = false;

    uint16_t audio_format = 0;
    uint16_t channels = 0;
    uint32_t sample_rate = 0;
    uint32_t byte_rate = 0;
    uint16_t block_align = 0;
    uint16_t bits_per_sample = 0;

    uint64_t data_offset = 0;
    uint32_t data_size = 0;

    uint64_t position = 12;

    while (position < riff_end) {
        if (riff_end - position < 8) {
            throw WavFormatException(
                filename_,
                "Incomplete chunk header"
            );
        }

        file_.seekg(
            static_cast<std::streamoff>(position),
            std::ios::beg
        );

        read_exact(file_, id.data(), 4, filename_);

        const uint32_t chunk_size =
            read_u32(file_, filename_);

        const uint64_t chunk_data = position + 8;
        const uint64_t chunk_end = chunk_data + chunk_size;

        // Учитываем padding для нечётных размеров.
        const uint64_t next_chunk =
            chunk_end + (chunk_size % 2);

        if (next_chunk > riff_end) {
            throw WavFormatException(
                filename_,
                "Chunk exceeds RIFF boundaries"
            );
        }

        if (is_chunk(id, "fmt ")) {
            if (has_fmt || chunk_size < 16) {
                throw WavFormatException(
                    filename_,
                    "Invalid fmt chunk"
                );
            }

            audio_format = read_u16(file_, filename_);
            channels = read_u16(file_, filename_);
            sample_rate = read_u32(file_, filename_);
            byte_rate = read_u32(file_, filename_);
            block_align = read_u16(file_, filename_);
            bits_per_sample = read_u16(file_, filename_);

            has_fmt = true;
        }
        else if (is_chunk(id, "data")) {
            if (has_data) {
                throw WavFormatException(
                    filename_,
                    "Multiple data chunks are not supported"
                );
            }

            data_offset = chunk_data;
            data_size = chunk_size;

            has_data = true;
        }

        position = next_chunk;
    }

    if (!has_fmt) {
        throw WavFormatException(
            filename_,
            "Missing fmt chunk"
        );
    }

    if (!has_data) {
        throw WavFormatException(
            filename_,
            "Missing data chunk"
        );
    }

    // Проверяем поддерживаемый аудиоформат.

    if (audio_format != 1) {
        throw WavFormatException(
            filename_,
            "Only PCM encoding is supported"
        );
    }

    if (channels != CHANNELS) {
        throw WavFormatException(
            filename_,
            "Only mono audio is supported"
        );
    }

    if (sample_rate != SAMPLE_RATE) {
        throw WavFormatException(
            filename_,
            "Only 44100 Hz sample rate is supported"
        );
    }

    if (bits_per_sample != BITS_PER_SAMPLE) {
        throw WavFormatException(
            filename_,
            "Only signed 16-bit PCM is supported"
        );
    }

    if (block_align != 2 || byte_rate != SAMPLE_RATE * 2) {
        throw WavFormatException(
            filename_,
            "Invalid PCM parameters"
        );
    }

    if (data_size % 2 != 0) {
        throw WavFormatException(
            filename_,
            "Invalid data chunk size"
        );
    }

    remaining_samples_ = data_size / 2;

    file_.clear();

    file_.seekg(
        static_cast<std::streamoff>(data_offset),
        std::ios::beg
    );

    if (!file_) {
        throw FileException(filename_, "seek");
    }
}

size_t WavReader::read(Sample* buffer, size_t count) {
    if (count == 0 || remaining_samples_ == 0) {
        return 0;
    }

    if (buffer == nullptr) {
        throw std::invalid_argument(
            "WavReader::read: buffer is null"
        );
    }

    const size_t to_read = static_cast<size_t>(
        std::min<uint64_t>(
            std::min(count, BUFFER_SIZE),
            remaining_samples_
        )
    );

    const size_t bytes_to_read = to_read * 2;

    file_.read(
        reinterpret_cast<char*>(raw_buffer_.data()),
        static_cast<std::streamsize>(bytes_to_read)
    );

    if (file_.gcount() !=
        static_cast<std::streamsize>(bytes_to_read)) {

        throw FileException(filename_, "read");
    }

    // Преобразуем little-endian байты в signed int16.
    for (size_t i = 0; i < to_read; ++i) {
        const uint16_t bits =
            static_cast<uint16_t>(raw_buffer_[i * 2]) |
            (static_cast<uint16_t>(raw_buffer_[i * 2 + 1]) << 8);

        // Преобразование без зависимости от поведения
        // преобразования uint16_t -> int16_t для больших значений.
        const int32_t value =
            bits >= 0x8000
                ? static_cast<int32_t>(bits) - 65536
                : static_cast<int32_t>(bits);

        buffer[i] = static_cast<Sample>(value);
    }

    remaining_samples_ -= to_read;

    return to_read;
}
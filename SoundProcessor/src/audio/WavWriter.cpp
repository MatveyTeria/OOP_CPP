#include "audio/WavWriter.h"

#include "exceptions/Exceptions.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>

WavWriter::WavWriter(const std::string& filename)
    : filename_(filename),
      file_(filename, std::ios::binary | std::ios::out | std::ios::trunc)
{
    if (!file_.is_open()) {
        throw FileException(filename_, "create");
    }

    // Пока размер данных неизвестен, записываем нулевой заголовок.
    write_header(0);
}

void WavWriter::write_header(std::uint32_t data_size) {
    const std::uint32_t file_size = 36 + data_size;

    // RIFF header.
    file_.write("RIFF", 4);

    // Размер файла без первых 8 байт.
    file_.put(static_cast<char>(file_size & 0xFF));
    file_.put(static_cast<char>((file_size >> 8) & 0xFF));
    file_.put(static_cast<char>((file_size >> 16) & 0xFF));
    file_.put(static_cast<char>((file_size >> 24) & 0xFF));

    file_.write("WAVE", 4);

    // fmt chunk.
    file_.write("fmt ", 4);

    // Размер fmt chunk = 16 для PCM.
    file_.put(16);
    file_.put(0);
    file_.put(0);
    file_.put(0);

    // Audio format = 1 (PCM).
    file_.put(1);
    file_.put(0);

    // Number of channels = 1.
    file_.put(CHANNELS);
    file_.put(0);

    // Sample rate = 44100.
    file_.put(static_cast<char>(SAMPLE_RATE & 0xFF));
    file_.put(static_cast<char>((SAMPLE_RATE >> 8) & 0xFF));
    file_.put(static_cast<char>((SAMPLE_RATE >> 16) & 0xFF));
    file_.put(static_cast<char>((SAMPLE_RATE >> 24) & 0xFF));

    // Byte rate = 88200.
    file_.put(static_cast<char>(BYTE_RATE & 0xFF));
    file_.put(static_cast<char>((BYTE_RATE >> 8) & 0xFF));
    file_.put(static_cast<char>((BYTE_RATE >> 16) & 0xFF));
    file_.put(static_cast<char>((BYTE_RATE >> 24) & 0xFF));

    // Block align = 2.
    file_.put(BLOCK_ALIGN);
    file_.put(0);

    // Bits per sample = 16.
    file_.put(BITS_PER_SAMPLE);
    file_.put(0);

    // data chunk.
    file_.write("data", 4);

    file_.put(static_cast<char>(data_size & 0xFF));
    file_.put(static_cast<char>((data_size >> 8) & 0xFF));
    file_.put(static_cast<char>((data_size >> 16) & 0xFF));
    file_.put(static_cast<char>((data_size >> 24) & 0xFF));

    if (!file_) {
        throw FileException(filename_, "write");
    }
}

void WavWriter::write_samples(
    const Sample* samples,
    std::size_t count
) {
    // Каждый Sample занимает 2 байта.
    std::array<char, BUFFER_SIZE * 2> raw_buffer{};

    for (std::size_t i = 0; i < count; ++i) {
        const std::uint16_t value =
            static_cast<std::uint16_t>(samples[i]);

        raw_buffer[i * 2] =
            static_cast<char>(value & 0xFF);

        raw_buffer[i * 2 + 1] =
            static_cast<char>((value >> 8) & 0xFF);
    }

    file_.write(
        raw_buffer.data(),
        static_cast<std::streamsize>(count * 2)
    );

    if (!file_) {
        throw FileException(filename_, "write");
    }
}

void WavWriter::finalize() {
    const std::uint32_t data_size =
        static_cast<std::uint32_t>(samples_written_ * 2);

    // Возвращаемся в начало файла и обновляем заголовок.
    file_.seekp(0, std::ios::beg);

    if (!file_) {
        throw FileException(filename_, "update");
    }

    write_header(data_size);

    file_.flush();

    if (!file_) {
        throw FileException(filename_, "write");
    }

    file_.close();

    if (file_.fail()) {
        throw FileException(filename_, "close");
    }

    finalized_ = true;
}

void WavWriter::write(IAudioStream& input) {
    if (finalized_) {
        throw std::logic_error(
            "WavWriter: write() has already been called"
        );
    }

    std::array<Sample, BUFFER_SIZE> buffer{};

    while (true) {
        const std::size_t samples_read =
            input.read(buffer.data(), buffer.size());

        if (samples_read == 0) {
            break;
        }

        if (samples_read > BUFFER_SIZE) {
            throw ProcessingException("");
        }

        const std::uint64_t bytes_to_write =
            static_cast<std::uint64_t>(samples_read) * 2;

        if (samples_written_ * 2 >
            MAX_DATA_SIZE - bytes_to_write) {
            throw ProcessingException("");
        }

        write_samples(buffer.data(), samples_read);

        samples_written_ += samples_read;
    }

    finalize();
}
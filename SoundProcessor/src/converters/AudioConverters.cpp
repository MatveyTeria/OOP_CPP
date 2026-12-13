#include "converters/AudioConverters.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {

constexpr std::uint32_t SAMPLE_RATE = 44100;

std::uint64_t seconds_to_samples(double seconds) {
    if (!std::isfinite(seconds) || seconds < 0) {
        throw std::invalid_argument("Invalid time value");
    }

    const long double samples =
        static_cast<long double>(seconds) * SAMPLE_RATE;

    if (samples >
        static_cast<long double>(
            std::numeric_limits<std::uint64_t>::max()
        )) {
        throw std::invalid_argument("Time value is too large");
    }

    return static_cast<std::uint64_t>(std::floor(samples));
}

}


// ============================================================
// MuteConverter
// ============================================================

MuteConverter::MuteConverter(
    std::unique_ptr<IAudioStream> input,
    double start_seconds,
    double end_seconds
)
    : input_(std::move(input)),
      start_sample_(seconds_to_samples(start_seconds)),
      end_sample_(seconds_to_samples(end_seconds))
{
    if (!input_) {
        throw std::invalid_argument(
            "MuteConverter: input is null"
        );
    }

    if (start_seconds >= end_seconds ||
        start_sample_ >= end_sample_) {
        throw std::invalid_argument(
            "MuteConverter: invalid interval"
        );
    }
}


std::size_t MuteConverter::read(
    Sample* buffer,
    std::size_t count
) {
    if (count == 0) {
        return 0;
    }

    if (buffer == nullptr) {
        throw std::invalid_argument(
            "MuteConverter::read: buffer is null"
        );
    }

    const std::size_t samples_read =
        input_->read(buffer, count);

    const std::uint64_t block_start = position_;
    const std::uint64_t block_end =
        position_ + samples_read;

    // Находим пересечение блока с интервалом заглушения.
    const std::uint64_t mute_start =
        std::max(block_start, start_sample_);

    const std::uint64_t mute_end =
        std::min(block_end, end_sample_);

    if (mute_start < mute_end) {
        const std::size_t local_start =
            static_cast<std::size_t>(
                mute_start - block_start
            );

        const std::size_t local_end =
            static_cast<std::size_t>(
                mute_end - block_start
            );

        std::fill(
            buffer + local_start,
            buffer + local_end,
            0
        );
    }

    position_ += samples_read;

    return samples_read;
}


// ============================================================
// MixConverter
// ============================================================

MixConverter::MixConverter(
    std::unique_ptr<IAudioStream> main_input,
    std::unique_ptr<IAudioStream> additional_input,
    double position_seconds
)
    : main_input_(std::move(main_input)),
      additional_input_(std::move(additional_input)),
      position_sample_(seconds_to_samples(position_seconds))
{
    if (!main_input_ || !additional_input_) {
        throw std::invalid_argument(
            "MixConverter: input is null"
        );
    }
}


// Читает до count сэмплов дополнительного потока.
// Продолжает чтение, если поток вернул неполный блок.
std::size_t MixConverter::read_additional(
    Sample* buffer,
    std::size_t count
) {
    std::size_t total_read = 0;

    while (total_read < count) {
        const std::size_t current_read =
            additional_input_->read(
                buffer + total_read,
                count - total_read
            );

        if (current_read == 0) {
            break;
        }

        total_read += current_read;
    }

    return total_read;
}


std::size_t MixConverter::read(
    Sample* buffer,
    std::size_t count
) {
    if (count == 0) {
        return 0;
    }

    if (buffer == nullptr) {
        throw std::invalid_argument(
            "MixConverter::read: buffer is null"
        );
    }

    std::size_t total_read = 0;

    // Обрабатываем основной поток небольшими блоками.
    while (total_read < count) {
        const std::size_t chunk_size =
            std::min(
                BUFFER_SIZE,
                count - total_read
            );

        const std::size_t main_read =
            main_input_->read(
                buffer + total_read,
                chunk_size
            );

        if (main_read == 0) {
            break;
        }

        const std::uint64_t block_start =
            main_position_;

        const std::uint64_t block_end =
            block_start + main_read;

        // Дополнительный поток пока не нужно использовать.
        if (block_end > position_sample_) {
            std::size_t mix_start = 0;

            // Если начало блока находится до позиции смешивания,
            // пропускаем начальную часть блока.
            if (block_start < position_sample_) {
                mix_start = static_cast<std::size_t>(
                    position_sample_ - block_start
                );
            }

            const std::size_t mix_count =
                main_read - mix_start;

            const std::size_t additional_read =
                read_additional(
                    additional_buffer_.data(),
                    mix_count
                );

            // Усредняем соответствующие сэмплы.
            for (std::size_t i = 0;
                 i < additional_read;
                 ++i) {

                const std::int32_t first =
                    buffer[total_read + mix_start + i];

                const std::int32_t second =
                    additional_buffer_[i];

                buffer[total_read + mix_start + i] =
                    static_cast<Sample>(
                        (first + second) / 2
                    );
            }
        }

        main_position_ += main_read;
        total_read += main_read;
    }

    return total_read;
}


// ============================================================
// GainConverter
// ============================================================

GainConverter::GainConverter(
    std::unique_ptr<IAudioStream> input,
    double coefficient
)
    : input_(std::move(input)),
      coefficient_(coefficient)
{
    if (!input_) {
        throw std::invalid_argument(
            "GainConverter: input is null"
        );
    }

    if (!std::isfinite(coefficient_) || coefficient_ < 0) {
        throw std::invalid_argument(
            "GainConverter: invalid coefficient"
        );
    }
}


std::size_t GainConverter::read(
    Sample* buffer,
    std::size_t count
) {
    if (count == 0) {
        return 0;
    }

    if (buffer == nullptr) {
        throw std::invalid_argument(
            "GainConverter::read: buffer is null"
        );
    }

    const std::size_t samples_read =
        input_->read(buffer, count);

    constexpr std::int32_t MIN_SAMPLE =
        std::numeric_limits<Sample>::min();

    constexpr std::int32_t MAX_SAMPLE =
        std::numeric_limits<Sample>::max();

    for (std::size_t i = 0; i < samples_read; ++i) {
        const long double value =
            static_cast<long double>(buffer[i]) *
            static_cast<long double>(coefficient_);
        Sample rounded = std::round(value);

        if (rounded >= MAX_SAMPLE)
            buffer[i] = static_cast<Sample>(MAX_SAMPLE);
        else if (rounded <= MIN_SAMPLE)
            buffer[i] = static_cast<Sample>(MIN_SAMPLE);
        else
            buffer[i] = rounded;
    }

    return samples_read;
}
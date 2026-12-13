#include "factory/ConverterFactories.h"

#include "audio/WavReader.h"
#include "converters/AudioConverters.h"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

// Преобразует строку в double.
// Проверяет, что вся строка была обработана.
double parse_double(const std::string& value) {
    std::size_t parsed = 0;
    double result = 0;

    try {
        result = std::stod(value, &parsed);
    }
    catch (const std::exception&) {
        throw std::invalid_argument(
            "Invalid numeric argument: " + value
        );
    }

    if (parsed != value.size() || !std::isfinite(result)) {
        throw std::invalid_argument(
            "Invalid numeric argument: " + value
        );
    }

    return result;
}


// Проверяет количество аргументов команды.
void check_args(
    const std::vector<std::string>& args,
    std::size_t expected,
    const std::string& command
) {
    if (args.size() != expected) {
        throw std::invalid_argument(
            command + ": expected " +
            std::to_string(expected) + " arguments, got " +
            std::to_string(args.size())
        );
    }
}


// Разбирает ссылку на входной файл: $1, $2, $3...
//
// Нумерация начинается с 1 и соответствует порядку
// всех входных файлов из командной строки.
// Например, $2 означает input_files[1].
std::size_t parse_input_reference(
    const std::string& reference,
    std::size_t input_count
) {
    if (reference.size() < 2 || reference[0] != '$') {
        throw std::invalid_argument(
            "Invalid input reference: " + reference
        );
    }

    std::size_t index = 0;

    for (std::size_t i = 1; i < reference.size(); ++i) {
        const char c = reference[i];

        if (c < '0' || c > '9') {
            throw std::invalid_argument(
                "Invalid input reference: " + reference
            );
        }

        const std::size_t digit =
            static_cast<std::size_t>(c - '0');

        if (index >
            (std::numeric_limits<std::size_t>::max() - digit) / 10) {
            throw std::invalid_argument(
                "Input reference is too large: " + reference
            );
        }

        index = index * 10 + digit;
    }

    if (index == 0 || index > input_count) {
        throw std::invalid_argument(
            "Input reference out of range: " + reference
        );
    }

    return index - 1;
}

}


// ============================================================
// MuteFactory
// ============================================================

std::unique_ptr<IAudioStream> MuteFactory::create(
    std::unique_ptr<IAudioStream> input,
    const std::vector<std::string>& args,
    const std::vector<std::string>& input_files
) const {
    check_args(args, 2, name());

    const double start = parse_double(args[0]);
    const double end = parse_double(args[1]);

    return std::make_unique<MuteConverter>(
        std::move(input),
        start,
        end
    );
}


// ============================================================
// GainFactory
// ============================================================

std::unique_ptr<IAudioStream> GainFactory::create(
    std::unique_ptr<IAudioStream> input,
    const std::vector<std::string>& args,
    const std::vector<std::string>& input_files
) const {
    check_args(args, 1, name());

    const double coefficient = parse_double(args[0]);

    return std::make_unique<GainConverter>(
        std::move(input),
        coefficient
    );
}


// ============================================================
// MixFactory
// ============================================================

std::unique_ptr<IAudioStream> MixFactory::create(
    std::unique_ptr<IAudioStream> input,
    const std::vector<std::string>& args,
    const std::vector<std::string>& input_files
) const {
    check_args(args, 2, name());

    const std::size_t input_index =
        parse_input_reference(args[0], input_files.size());

    const double position = parse_double(args[1]);

    // Открываем дополнительный WAV.
    // Новый WavReader начинает чтение с начала файла.
    auto additional_input =
        std::make_unique<WavReader>(
            input_files[input_index]
        );

    return std::make_unique<MixConverter>(
        std::move(input),
        std::move(additional_input),
        position
    );
}
#pragma once
#include <stdint-gcc.h>
#include <cstddef>

using Sample = int16_t;

class IAudioStream {
public:
    virtual ~IAudioStream() = default;

    // Читает не более count сэмплов.
    // Возвращает фактическое количество прочитанных сэмплов.
    virtual size_t read(Sample* buffer, std::size_t count) = 0;
};
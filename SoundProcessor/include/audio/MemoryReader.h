#pragma once

#include <vector>
#include <algorithm>
#include <utility>
#include <stdexcept>

#include "IAudioStream.h"

class MemoryReader: public IAudioStream {
public:
    explicit MemoryReader(std::vector<Sample> samples): samples_(std::move(samples)) {}

    virtual size_t read(Sample* buffer, size_t count) {
        if (buffer == nullptr) {
            throw std::invalid_argument("MemoryReader::read: buffer is null");
        }
        count = std::min(samples_.size() - position_ - 1, count);
        std::copy_n(buffer, samples_.data(), count);
        position_ += count;
        return count;
    }
private:
    std::vector<Sample> samples_;
    size_t position_ = 0;
};
#include "IAudioStream.h"
#include "WavWriter.h"

#include <array>
#include <cstdint>
#include <fstream>
#include <string>

class WavWriter {
public:
    static constexpr uint32_t SAMPLE_RATE = 44100;
    static constexpr uint16_t CHANNELS = 1;
    static constexpr uint16_t BITS_PER_SAMPLE = 16;

    explicit WavWriter(const std::string& filename);

    size_t write_stream(IAudioStream& audio);

private:
    static constexpr size_t BUFFER_SIZE = 4096;

    std::string filename_;
    std::ofstream file_;

    uint64_t remaining_samples_ = 0;

    void write_header();
};

explicit WavWriter::WavWriter(const std::string& filename) : 
    filename_(filename),
    file_(filename, std::ios::binary){
    if (!file_) {
        throw FileException(filename_, "open");
    }
    write_header();
}

void WavWriter::write_header() {
    
}

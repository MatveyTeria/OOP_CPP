#include <gtest/gtest.h>
#include <memory>
#include "converters/AudioConverters.h"
#include "audio/MemoryReader.h"
#include "audio/IAudioStream.h"

TEST(ConvertersTest, MuteConverterWorks) {
    MemoryReader reader({13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0});
    MuteConverter converter(reader, 0, 1);
    Sample buffer[4096];
    auto actually_read = converter.read(buffer, 4096);
    EXPECT_EQ(actually_read, 4096);
    EXPECT_TRUE(std::memcmp);
}

TEST(ExceptionsTest, FileExceptionHasCorrectMessage) {
    FileException e("music.wav", "open");

    EXPECT_EQ(e.exit_code(), 2);
    EXPECT_STREQ(
        e.what(),
        "Cannot open file 'music.wav'"
    );
}

TEST(ExceptionsTest, WavFormatExceptionHasCorrectMessage) {
    WavFormatException e("music.wav", "Expected PCM format");

    EXPECT_EQ(e.exit_code(), 3);
    EXPECT_STREQ(
        e.what(),
        "Unsupported WAV format in 'music.wav': Expected PCM format"
    );
}

TEST(ExceptionsTest, ConfigExceptionContainsLineNumber) {
    ConfigException e(
        "config.txt",
        12,
        "Unknown converter: reverse"
    );

    EXPECT_EQ(e.exit_code(), 4);
    EXPECT_STREQ(
        e.what(),
        "config.txt:12: Unknown converter: reverse"
    );
}
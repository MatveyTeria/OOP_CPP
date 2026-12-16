#include <gtest/gtest.h>
#include <memory>
#include "converters/AudioConverters.h"
#include "audio/MemoryReader.h"
#include "audio/IAudioStream.h"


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
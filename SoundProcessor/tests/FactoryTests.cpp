#include <gtest/gtest.h>
#include "factory/ConverterFactories.h"
#include "exceptions/Exceptions.h"

TEST(ExceptionsTest, CommandLineExceptionHasCorrectExitCode) {
    CommandLineException e("Invalid arguments");

    EXPECT_EQ(e.exit_code(), 1);
    EXPECT_STREQ(e.what(), "Invalid arguments");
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
#include <gtest/gtest.h>

#include <filesystem>
#include <vector>

#include "audio/WavReader.h"
#include "exceptions/Exceptions.h"
#include "TestUtils.h"

using namespace TestUtils;

class WavReaderTest : public ::testing::Test {
protected:
    std::filesystem::path path = temp_file("sound_processor_reader_test.wav");

    void TearDown() override {
        std::filesystem::remove(path);
    }
};

TEST_F(WavReaderTest, ReadsSamples) {
    const std::vector<Sample> expected = {
        100, -100, 200, -200, 32767, -32768
    };

    create_wav(path, expected);

    WavReader reader(path.string());

    Sample buffer[10]{};
    const std::size_t count = reader.read(buffer, 10);

    ASSERT_EQ(count, expected.size());

    for (std::size_t i = 0; i < count; ++i) {
        EXPECT_EQ(buffer[i], expected[i]);
    }
}

TEST_F(WavReaderTest, ReadsDataInSeveralParts) {
    const std::vector<Sample> expected = {
        10, 20, 30, 40, 50
    };

    create_wav(path, expected);

    WavReader reader(path.string());

    Sample buffer[2]{};

    EXPECT_EQ(reader.read(buffer, 2), 2);
    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 20);

    EXPECT_EQ(reader.read(buffer, 2), 2);
    EXPECT_EQ(buffer[0], 30);
    EXPECT_EQ(buffer[1], 40);

    EXPECT_EQ(reader.read(buffer, 2), 1);
    EXPECT_EQ(buffer[0], 50);

    EXPECT_EQ(reader.read(buffer, 2), 0);
}

TEST_F(WavReaderTest, ReturnsZeroForZeroCount) {
    create_wav(path, {1, 2, 3});

    WavReader reader(path.string());

    EXPECT_EQ(reader.read(nullptr, 0), 0);
}

TEST_F(WavReaderTest, RejectsUnsupportedFormat) {
    create_wav(path, {1, 2, 3}, 3);

    EXPECT_THROW(
        WavReader reader(path.string()),
        WavFormatException
    );
}

TEST_F(WavReaderTest, ThrowsWhenFileDoesNotExist) {
    const auto missing_path = temp_file("nonexistent_audio.wav");
    std::filesystem::remove(missing_path);

    EXPECT_THROW(
        WavReader reader(missing_path.string()),
        FileException
    );
}

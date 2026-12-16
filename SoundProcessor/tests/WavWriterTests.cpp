#include <gtest/gtest.h>

#include <filesystem>
#include <vector>

#include "audio/WavReader.h"
#include "audio/WavWriter.h"
#include "TestUtils.h"

using namespace TestUtils;

class WavWriterTest : public ::testing::Test {
protected:
    std::filesystem::path path = temp_file("sound_processor_writer_test.wav");

    void TearDown() override {
        std::filesystem::remove(path);
    }
};

TEST_F(WavWriterTest, WritesSamplesCorrectly) {
    const std::vector<Sample> expected = {
        100, -100, 200, -200, 32767, -32768
    };

    VectorStream input(expected);

    {
        WavWriter writer(path.string());
        writer.write(input);
    }

    WavReader reader(path.string());

    Sample buffer[10]{};
    const std::size_t count = reader.read(buffer, 10);

    ASSERT_EQ(count, expected.size());

    for (std::size_t i = 0; i < count; ++i) {
        EXPECT_EQ(buffer[i], expected[i]);
    }

    EXPECT_EQ(reader.read(buffer, 10), 0);
}

TEST_F(WavWriterTest, WritesEmptyStream) {
    VectorStream input({});

    {
        WavWriter writer(path.string());
        writer.write(input);
    }

    WavReader reader(path.string());

    Sample buffer[10]{};
    EXPECT_EQ(reader.read(buffer, 10), 0);
}

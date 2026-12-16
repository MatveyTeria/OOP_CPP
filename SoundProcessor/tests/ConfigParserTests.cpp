#include <gtest/gtest.h>

#include <fstream>
#include <filesystem>
#include <string>

#include "config/ConfigParser.h"
#include "exceptions/Exceptions.h"
#include "TestUtils.h"

using namespace TestUtils;

class ConfigParserTest : public ::testing::Test {
protected:
    ConfigParser parser;
    std::filesystem::path path = temp_file("sound_processor_config_test.txt");

    void TearDown() override {
        std::filesystem::remove(path);
    }

    void create_config(const std::string& content) {
        std::ofstream file(path);
        file << content;
    }
};

TEST_F(ConfigParserTest, ParsesCommands) {
    create_config(
        "mute 1 5\n"
        "gain 0.5\n"
        "mix $2 10\n"
    );

    const auto commands = parser.parse(path.string());

    ASSERT_EQ(commands.size(), 3);

    EXPECT_EQ(commands[0].name, "mute");
    EXPECT_EQ(commands[0].args, (std::vector<std::string>{"1", "5"}));
    EXPECT_EQ(commands[0].line_number, 1);

    EXPECT_EQ(commands[1].name, "gain");
    EXPECT_EQ(commands[1].args, (std::vector<std::string>{"0.5"}));
    EXPECT_EQ(commands[1].line_number, 2);

    EXPECT_EQ(commands[2].name, "mix");
    EXPECT_EQ(commands[2].args, (std::vector<std::string>{"$2", "10"}));
    EXPECT_EQ(commands[2].line_number, 3);
}

TEST_F(ConfigParserTest, IgnoresCommentsAndEmptyLines) {
    create_config(
        "# This is a comment\n"
        "\n"
        "mute 1 5 # inline comment\n"
        "   \n"
        "gain 0.5\n"
    );

    const auto commands = parser.parse(path.string());

    ASSERT_EQ(commands.size(), 2);

    EXPECT_EQ(commands[0].name, "mute");
    EXPECT_EQ(commands[0].line_number, 3);

    EXPECT_EQ(commands[1].name, "gain");
    EXPECT_EQ(commands[1].line_number, 5);
}

TEST_F(ConfigParserTest, EmptyFileReturnsNoCommands) {
    create_config("");

    const auto commands = parser.parse(path.string());

    EXPECT_TRUE(commands.empty());
}

TEST_F(ConfigParserTest, ThrowsWhenFileDoesNotExist) {
    const auto missing_path = temp_file("nonexistent_config.txt");
    std::filesystem::remove(missing_path);

    EXPECT_THROW(
        parser.parse(missing_path.string()),
        FileException
    );
}

CXX      := g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g -O0 -Iinclude
GTEST_FLAGS := ...

LIB_SRCS := src/audio/WavReader.cpp src/config/ConfigParser.cpp \
	src/converters/AudioConverters.cpp src/factory/ConverterFactories.cpp \
	src/factory/ConverterRegistry.cpp src/audio/WavWriter.cpp
LIB_OBJS := $(LIB_SRCS:.cpp=.o)

TEST_SRCS := tests/ExceptionsTests.cpp tests/TestUtils.cpp \
			 tests/WavReaderTests.cpp tests/WavWriterTests.cpp
TEST_OBJS := $(TEST_SRCS:.cpp=.o)

export TMPDIR := $(CURDIR)/tmp
export TMP    := $(CURDIR)/tmp
export TEMP   := $(CURDIR)/tmp

.PHONY: all test clean

all: app

app: app/main.o $(LIB_OBJS)
	$(CXX) $^ -o $@

run_tests: $(TEST_OBJS) $(LIB_OBJS)
	$(CXX) $^ -LC:/msys64/ucrt64/lib -lgtest -lgtest_main -o $@

test: run_tests
	./run_tests

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(LIB_OBJS) $(TEST_OBJS) app/main.o run_tests
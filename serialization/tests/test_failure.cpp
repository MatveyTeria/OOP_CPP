#include <gtest/gtest.h>

#include <cstdint>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>

#include "serialize/serialize.h"

namespace {

template <typename T>
std::string to_bytes(const T& value) {
    std::ostringstream oss(std::ios::out | std::ios::binary);
    ser::serialize(value, oss);
    return oss.str();
}

template <typename T>
T from_bytes(const std::string& bytes) {
    std::istringstream iss(bytes, std::ios::in | std::ios::binary);
    T value{};
    ser::deserialize(value, iss);
    return value;
}

template <typename T>
T roundtrip(const T& value) {
    return from_bytes<T>(to_bytes(value));
}

} // namespace

// ---- Примитивы -------------------------------------------------------

TEST(Serialize, PrimitiveRoundtrip) {
    ser::serialize();
}

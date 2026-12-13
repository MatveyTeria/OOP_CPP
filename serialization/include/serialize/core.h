#pragma once

#include <concepts>
#include <cstddef>
#include <istream>
#include <ostream>
#include <type_traits>

namespace ser {

template <typename T> struct serializer;
template <typename T> struct deserializer;

template <typename T>
concept Serializable = requires(const T& obj, std::ostream& os) {
    { serializer<T>::apply(obj, os) } -> std::same_as<void>;
};

template <typename T>
concept Deserializable = requires(T& obj, std::istream& is) {
    { deserializer<T>::apply(obj, is) } -> std::same_as<void>;
};

template <typename T>
    requires std::is_trivially_copyable_v<T>
struct serializer<T> {
    static void apply(const T& obj, std::ostream& os) {
        os.write(reinterpret_cast<const char*>(&obj),
                 static_cast<std::streamsize>(sizeof(T)));
    }
};

template <typename T>
    requires std::is_trivially_copyable_v<T>
struct deserializer<T> {
    static void apply(T& val, std::istream& is) {
        is.read(reinterpret_cast<char*>(&val),
                static_cast<std::streamsize>(sizeof(T)));
    }
};


template <Serializable T>
void serialize(const T& obj, std::ostream& os) {
    serializer<T>::apply(obj, os);
}

template <Deserializable T>
void deserialize(T& obj, std::istream& is) {
    deserializer<T>::apply(obj, is);
}

} // namespace ser
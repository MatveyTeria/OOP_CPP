#pragma once

#include "audio/IAudioStream.h"

#include <memory>
#include <string>
#include <vector>

class IConverterFactory {
public:
    virtual ~IConverterFactory() = default;

    // Имя команды в конфигурационном файле.
    virtual std::string name() const = 0;

    // Описание команды для --help.
    virtual std::string description() const = 0;

    // Синтаксис команды для --help.
    virtual std::string syntax() const = 0;

    // Создаёт конвертер, оборачивающий input.
    virtual std::unique_ptr<IAudioStream> create(
        std::unique_ptr<IAudioStream> input,
        const std::vector<std::string>& args,
        const std::vector<std::string>& input_files
    ) const = 0;
};
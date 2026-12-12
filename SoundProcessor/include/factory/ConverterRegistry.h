#pragma once

#include "factory/IConverterFactory.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

class ConverterRegistry {
public:
    // Регистрирует новую фабрику.
    void register_factory(
        std::unique_ptr<IConverterFactory> factory
    );

    // Создаёт конвертер по имени команды.
    std::unique_ptr<IAudioStream> create(
        const std::string& name,
        std::unique_ptr<IAudioStream> input,
        const std::vector<std::string>& args,
        const std::vector<std::string>& input_files
    ) const;

    // Генерирует справку по всем зарегистрированным командам.
    std::string help() const;

    void register_default(void);

private:
    std::map<
        std::string, std::unique_ptr<IConverterFactory>
    > factories_;
};
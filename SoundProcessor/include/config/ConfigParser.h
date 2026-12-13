#pragma once

#include <string>
#include <vector>
#include <cstddef>
#include <iostream>

struct ConverterCommand {
    std::string name;
    std::vector<std::string> args;
    std::size_t line_number;
};


class ConfigParser {
public:
    // Читает конфигурационный файл и возвращает список команд.
    std::vector<ConverterCommand> parse(
        const std::string& filename
    ) const;
};
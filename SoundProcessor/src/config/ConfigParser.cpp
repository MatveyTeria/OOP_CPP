#include "config/ConfigParser.h"

#include "exceptions/Exceptions.h"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

std::vector<ConverterCommand> ConfigParser::parse(
    const std::string& filename
) const {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw FileException(filename, "open");
    }

    std::vector<ConverterCommand> commands;

    std::string line;
    std::size_t line_number = 0;

    while (std::getline(file, line)) {
        ++line_number;

        // Удаляем комментарий.
        const std::size_t comment_pos = line.find('#');

        if (comment_pos != std::string::npos) {
            line.erase(comment_pos);
        }

        // Разбираем строку на отдельные токены.
        std::istringstream stream(line);

        ConverterCommand command;
        command.line_number = line_number;

        // Первое слово — имя команды.
        if (!(stream >> command.name)) {
            // Пустая строка или строка с одним комментарием.
            continue;
        }

        // Все оставшиеся слова — аргументы.
        std::string argument;

        while (stream >> argument) {
            command.args.push_back(argument);
        }

        commands.push_back(std::move(command));
    }

    if (file.bad()) {
        throw FileException(filename, "read");
    }

    return commands;
}
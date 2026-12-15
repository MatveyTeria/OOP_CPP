#include "audio/WavReader.h"
#include "audio/WavWriter.h"

#include "config/ConfigParser.h"
#include "converters/AudioConverters.h"
#include "factory/ConverterFactories.h"
#include "factory/ConverterRegistry.h"

#include "exceptions/Exceptions.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <utility>
#include <cstring>

// sound_processor -h
// sound_processor -c config.txt output.wav input1.wav input2.wav ...

void print_usage() {
    std::cout
        << "Usage:\n"
        << "  sound_processor -h\n"
        << "  sound_processor -c <config.txt> <output.wav> "
        << "<input1.wav> [input2.wav ...]\n";
}

int main(int argc, char* argv[]) {
    try {
        ConverterRegistry registry;
        ConfigParser config_parser;

        // Регистрируем стандартные конвертеры.
        registry.register_default();

        // Справка.
        if (argc == 2 && std::strcmp(argv[1], "-h") == 0) {
            registry.help();
            return 0;
        }

        // Проверяем аргументы командной строки.
        if (argc < 5 || std::strcmp(argv[1], "-c") != 0) {
            print_usage();
            return 1;
        }

        const std::string config_file = argv[2];
        const std::string output_file = argv[3];

        // Сохраняем пути ко всем входным WAV-файлам.
        std::vector<std::string> input_files;

        for (int i = 4; i < argc; ++i) {
            input_files.emplace_back(argv[i]);
        }

        // Читаем конфигурацию.
        const std::vector<ConverterCommand> commands =
            config_parser.parse(config_file);

        // Создаём начальный поток из первого входного WAV.
        std::unique_ptr<IAudioStream> current_stream =
            std::make_unique<WavReader>(input_files[0]);

        // Последовательно применяем конвертеры.
        for (const ConverterCommand& command : commands) {
            try {
                current_stream = registry.create(
                    command.name,
                    std::move(current_stream),
                    command.args,
                    input_files
                );
            }
            catch (const SoundProcessorException&) {
                throw;
            }
            catch (const std::exception& e) {
                // Добавляем номер строки конфигурации
                // к ошибке создания конвертера.
                throw ConfigException(
                    config_file,
                    command.line_number,
                    e.what()
                );
            }
        }

        // Записываем результат в выходной WAV.
        WavWriter writer(output_file);
        writer.write(*current_stream);

        return 0;
    }
    catch (const SoundProcessorException& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return e.exit_code();
    }
    catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return 7;
    }
    catch (...) {
        std::cerr << "Unknown error\n";
        return 8;
    }
}
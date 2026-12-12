#include "WavReader.h"
#include "AudioConverters.h"
#include "ConverterFactories.h"
#include "ConfigParser.h"
#include "ConverterRegistry.h"
#include "WavWriter.h"

#include <string>

// sound_processor -c config.txt output.wav input1.wav input2.wav ...
int main(int argc, char* argv[]) {
    ConverterRegistry registry;
    ConfigParser config_parser;
    registry.register_default();

    if (argc == 2 && argv[1] == "-h") {
        registry.help();
        return 0;
    }
    if (argc < 5) {
        printf("Not enough arguments\nUsage: sound_processor -c <config.txt> <output.wav> <input1.wav> <input2.wav> ...");
        return -1;
    }

    std::string config_file(argv[2]);
    std::string output(argv[3]);
    std::vector<std::string> inputs{};
    inputs.push_back("");
    for (int i = 4; i < argc; i++)
        inputs.push_back(static_cast<std::string>(argv[i]));
    
    auto commands = config_parser.parse(config_file);
    IAudioStream current_stream = WavReader(inputs[0]);
    for (ConverterCommand command: commands) {
        current_stream = registry.create(command.name, current_stream, args, inputs);
    }

    WavWriter writer(output);

    return 0;
}
#include "factory/ConverterRegistry.h"
#include "factory/ConverterFactories.h"

#include <stdexcept>
#include <utility>


void ConverterRegistry::register_factory(
    std::unique_ptr<IConverterFactory> factory
) {
    if (!factory) {
        throw std::invalid_argument(
            "Cannot register null factory"
        );
    }

    const std::string factory_name = factory->name();

    if (factory_name.empty()) {
        throw std::invalid_argument(
            "Factory name cannot be empty"
        );
    }

    if (factories_.find(factory_name) != factories_.end()) {
        throw std::invalid_argument(
            "Factory already registered: " + factory_name
        );
    }

    factories_.emplace(
        factory_name,
        std::move(factory)
    );
}


std::unique_ptr<IAudioStream> ConverterRegistry::create(
    const std::string& name,
    std::unique_ptr<IAudioStream> input,
    const std::vector<std::string>& args,
    const std::vector<std::string>& input_files
) const {
    const auto it = factories_.find(name);

    if (it == factories_.end()) {
        throw std::invalid_argument(
            "Unknown converter: " + name
        );
    }

    return it->second->create(
        std::move(input),
        args,
        input_files
    );
}


std::string ConverterRegistry::help() const {
    std::string result = "Available converters:\n\n";

    for (const auto& [name, factory] : factories_) {
        result += factory->syntax();
        result += "\n    ";
        result += factory->description();
        result += "\n\n";
    }

    return result;
}

void ConverterRegistry::register_default(void) const {
    register_factory(std::make_unique<MuteFactory>());
    register_factory(std::make_unique<MixFactory>());
    register_factory(std::make_unique<GainFactory>());
}
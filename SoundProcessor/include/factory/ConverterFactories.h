#pragma once

#include "factory/IConverterFactory.h"


class MuteFactory final : public IConverterFactory {
public:
    std::string name() const override {return "mute";}

    std::string description() const override {return "Mute audio during the specified time interval";}

    std::string syntax() const override {return "mute <start> <end>";}

    std::unique_ptr<IAudioStream> create(
        std::unique_ptr<IAudioStream> input,
        const std::vector<std::string>& args,
        const std::vector<std::string>& input_files
    ) const override;
};


class MixFactory final : public IConverterFactory {
public:
    std::string name() const override {return "mix";}

    std::string description() const override {return "Mix the current stream with another WAV file";}

    std::string syntax() const override {return "mix $<input_number> <position>";}

    std::unique_ptr<IAudioStream> create(
        std::unique_ptr<IAudioStream> input,
        const std::vector<std::string>& args,
        const std::vector<std::string>& input_files
    ) const override;
};


class GainFactory final : public IConverterFactory {
public:
    std::string name() const override {return "gain";}

    std::string description() const override {return "Change audio volume using a coefficient";}

    std::string syntax() const override {return  "gain <coefficient>";}

    std::unique_ptr<IAudioStream> create(
        std::unique_ptr<IAudioStream> input,
        const std::vector<std::string>& args,
        const std::vector<std::string>& input_files
    ) const override;
};
#pragma once

#include <cstdint>
#include <memory>

#include "audio/IAudioOutput.hpp"
#include "config/Config.hpp"

class I2sStreamOutput : public IAudioOutput {
public:
    I2sStreamOutput();
    ~I2sStreamOutput() override;
    auto begin() -> bool override;
    auto stream() -> AudioStream& override;
    auto sampleRate() const -> uint32_t override { return SAMPLE_RATE_44100; };

protected:
    struct Impl;
    std::unique_ptr<Impl> p_;
};

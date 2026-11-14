#include "audio/outputs/I2sStreamOutput.hpp"

#include <AudioTools/CoreAudio/AudioI2S/I2SStream.h>

#include "config/Pins.hpp"

struct I2sStreamOutput::Impl {
    I2SStream i2s;
};

I2sStreamOutput::I2sStreamOutput() : p_(std::make_unique<Impl>()) {};

I2sStreamOutput::~I2sStreamOutput() = default;

auto I2sStreamOutput::begin() -> bool {
    auto cfg = p_->i2s.defaultConfig(audio_tools::TX_MODE);
    cfg.pin_bck = PIN_I2S_BCLK;
    cfg.pin_ws = PIN_I2S_LRCK;
    cfg.pin_data = PIN_I2S_DOUT;
    cfg.sample_rate = SAMPLE_RATE_44100;
    cfg.channels = CHANNELS;
    cfg.bits_per_sample = BITS_PER_SAMPLE;
    cfg.buffer_count = DEFAULT_DMA_DESC;
    cfg.buffer_size = DEFAULT_DMA_FRAME;
    return p_->i2s.begin(cfg);
}

auto I2sStreamOutput::stream() -> AudioStream& { return p_->i2s; }

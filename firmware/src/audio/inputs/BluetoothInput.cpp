#include "audio/inputs/BluetoothInput.hpp"

#include <AudioTools.h>
#include <AudioTools/Communication/A2DPStream.h>

#include "config/Config.hpp"

struct BluetoothInput::Impl {
    audio_tools::A2DPStream a2dp;
    A2DPNoVolumeControl no_volume_control;
    std::function<void(float)> on_volume_changed;
    bool running = false;

    static Impl* self_;

    Impl() { self_ = this; }
    ~Impl() { self_ = nullptr; }

    static void avrcVolumeChanged(int volume) {
        if (self_ != nullptr && self_->on_volume_changed) {
            self_->on_volume_changed(
                static_cast<float>(volume) / static_cast<float>(A2DP_MAX_VOLUME)
            );
        }
    }
};

BluetoothInput::Impl* BluetoothInput::Impl::self_ = nullptr;

BluetoothInput::BluetoothInput() = default;

BluetoothInput::~BluetoothInput() = default;

auto BluetoothInput::begin() -> bool {
    auto cfg = p_->a2dp.defaultConfig(audio_tools::RX_MODE);
    cfg.name = PRODUCT_NAME;
    cfg.wait_for_connection = false;
    p_->a2dp.sink().set_volume_control(&p_->no_volume_control);
    p_->running = p_->a2dp.begin(cfg);
    if (p_->running) {
        p_->a2dp.sink().set_avrc_rn_volumechange(&p_->avrcVolumeChanged);
    }
    return p_->running;
}

void BluetoothInput::end() {
    p_->a2dp.end();
    p_->running = false;
}

auto BluetoothInput::isActive() const -> bool { return p_->running; }

auto BluetoothInput::stream() -> audio_tools::AudioStream& { return p_->a2dp; }

void BluetoothInput::setRemoteVolume(float volume) { p_->a2dp.setVolume(volume); }

void BluetoothInput::setOnVolumeChanged(std::function<void(float)> callback) {
    p_->on_volume_changed = std::move(callback);
}

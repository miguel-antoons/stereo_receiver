#include "audio/inputs/BluetoothInput.hpp"

#include <AudioTools.h>
#include <AudioTools/Communication/A2DPStream.h>

#include "config/Config.hpp"

// The A2DP objects live in this translation unit only (see note in the header).
struct BluetoothInput::Impl {
    audio_tools::A2DPStream a2dp;
    A2DPNoVolumeControl no_volume_control;
    std::function<void(float)> on_volume_changed;
};

BluetoothInput* BluetoothInput::self_ = nullptr;

BluetoothInput::BluetoothInput() : impl_(std::make_unique<Impl>()) { self_ = this; }

BluetoothInput::~BluetoothInput() = default;

auto BluetoothInput::begin() -> bool {
    auto cfg = this->impl_->a2dp.defaultConfig(audio_tools::RX_MODE);
    cfg.name = PRODUCT_NAME;
    cfg.wait_for_connection = false;
    this->impl_->a2dp.sink().set_volume_control(&impl_->no_volume_control);
    this->running_ = this->impl_->a2dp.begin(cfg);
    if (this->running_) {
        this->impl_->a2dp.sink().set_avrc_rn_volumechange(&BluetoothInput::avrcVolumeChanged_);
    }
    return this->running_;
}

void BluetoothInput::end() {
    this->impl_->a2dp.end();
    this->running_ = false;
}

auto BluetoothInput::stream() -> audio_tools::AudioStream& { return this->impl_->a2dp; }

void BluetoothInput::setRemoteVolume(float volume) { this->impl_->a2dp.setVolume(volume); }

void BluetoothInput::setOnVolumeChanged(std::function<void(float)> callback) {
    this->impl_->on_volume_changed = std::move(callback);
}

void BluetoothInput::avrcVolumeChanged_(int volume) {
    if (self_ != nullptr && self_->impl_ && self_->impl_->on_volume_changed) {
        self_->impl_->on_volume_changed(
            static_cast<float>(volume) / static_cast<float>(A2DP_MAX_VOLUME)
        );
    }
}

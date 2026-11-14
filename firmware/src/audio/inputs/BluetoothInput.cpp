#include "audio/inputs/BluetoothInput.hpp"

#include "config/Config.hpp"

BluetoothInput* BluetoothInput::self_ = nullptr;

auto BluetoothInput::begin() -> bool {
    auto cfg = this->a2dp_.defaultConfig(audio_tools::RX_MODE);
    cfg.name = PRODUCT_NAME;
    cfg.wait_for_connection = false;
    this->a2dp_.sink().set_volume_control(&this->no_volume_control_);
    this->running_ = this->a2dp_.begin(cfg);
    if (this->running_) {
        this->a2dp_.sink().set_avrc_rn_volumechange(&BluetoothInput::avrcVolumeChanged_);
    }
    return this->running_;
}

void BluetoothInput::end() {
    this->a2dp_.end();
    this->running_ = false;
}

void BluetoothInput::avrcVolumeChanged_(int volume) {
    if (self_ != nullptr && self_->on_volume_changed_) {
        self_->on_volume_changed_(static_cast<float>(volume) / static_cast<float>(A2DP_MAX_VOLUME));
    }
}

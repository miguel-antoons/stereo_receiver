#pragma once

#include <AudioTools.h>
#include <AudioTools/Communication/A2DPStream.h>

#include <functional>

#include "audio/IAudioInput.hpp"

class BluetoothInput : public IAudioInput {
public:
    BluetoothInput() { self_ = this; };
    auto begin() -> bool override;                                      // start the A2DP sink
    void end() override;                                                // stop the A2DP sink
    auto isActive() const -> bool override { return this->running_; };  // peer connected?
    auto type() const -> AudioSourceType override { return AudioSourceType::Bluetooth; };
    auto name() const -> const char* override { return "Bluetooth"; };
    auto stream() -> audio_tools::AudioStream& override { return this->a2dp_; };
    void setRemoteVolume(float volume) override { this->a2dp_.setVolume(volume); };
    void setOnVolumeChanged(std::function<void(float)> callback) override {
        this->on_volume_changed_ = std::move(callback);
    }

private:
    bool running_ = false;
    audio_tools::A2DPStream a2dp_;
    A2DPNoVolumeControl no_volume_control_;
    std::function<void(float)> on_volume_changed_;
    static BluetoothInput* self_;

    static void avrcVolumeChanged_(int volume);  // trampoline: AVRCP -> on_volume_changed_
};

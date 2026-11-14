#pragma once

#include <functional>
#include <memory>

#include "audio/IAudioInput.hpp"

class BluetoothInput : public IAudioInput {
public:
    BluetoothInput();
    ~BluetoothInput() override;
    auto begin() -> bool override;                                      // start the A2DP sink
    void end() override;                                                // stop the A2DP sink
    auto isActive() const -> bool override { return this->running_; };  // peer connected?
    auto type() const -> AudioSourceType override { return AudioSourceType::Bluetooth; };
    auto name() const -> const char* override { return "Bluetooth"; };
    auto stream() -> audio_tools::AudioStream& override;
    void setRemoteVolume(float volume) override;
    void setOnVolumeChanged(std::function<void(float)> callback) override;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    bool running_ = false;
    static BluetoothInput* self_;

    static void avrcVolumeChanged_(int volume);  // trampoline: AVRCP -> on_volume_changed_
};

#pragma once

#include <AudioTools/CoreAudio/BaseStream.h>

#include <cstdint>
#include <functional>

enum class AudioSourceType : std::uint8_t { Bluetooth, Wifi, Optical, Jack, Usb };

class IAudioInput {
public:
    virtual ~IAudioInput() = default;
    virtual auto begin() -> bool = 0;  // start hardware/BT stack
    virtual void end() = 0;            // stop + release
    virtual auto type() const -> AudioSourceType = 0;
    virtual auto name() const -> const char* = 0;
    virtual auto isActive() const -> bool = 0;  // e.g. BT peer connected
    virtual auto stream() -> AudioStream& = 0;
    virtual void setRemoteVolume(float volume) {
        (void)volume;
    }  // push the receiver volume to the source
    virtual void setOnVolumeChanged(std::function<void(float)> callback) {
        (void)callback;
    }  // subscribe to volume changes coming from the source
};

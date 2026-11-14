#pragma once

#include <cstdint>
#include <memory>

#include "audio/IAudioInput.hpp"

class InputManager {
public:
    InputManager();
    ~InputManager();
    void registerInput(std::unique_ptr<IAudioInput> input);  // adding a source = one line here
    void setOnInputChanged(std::function<void(IAudioInput&)> callback);
    auto select(AudioSourceType type) -> bool;  // ends current, begins + notifies new
    void selectNext();                          // button cycles through registered inputs
    auto active() -> IAudioInput*;

private:
    struct Impl;
    std::unique_ptr<Impl> p_;
};

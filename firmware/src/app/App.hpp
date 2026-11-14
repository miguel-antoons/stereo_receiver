#pragma once

#include <memory>

class App {
public:
    App();
    ~App() = default;
    void setup();
    void run();
    void setVolume(float volume);
    void toggleMute();
    auto volume() -> float;

private:
    struct Impl;
    std::unique_ptr<Impl> p_;
};

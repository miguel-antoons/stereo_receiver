#include "app/InputManager.hpp"

#include <esp32-hal-log.h>

#include <cstdint>

#include "audio/IAudioInput.hpp"

struct InputManager::Impl {
    uint8_t selected_input_idx{0};
    std::vector<std::unique_ptr<IAudioInput>> inputs;
    std::function<void(IAudioInput&)> on_input_changed;

    void prepareInput(uint8_t next_input) {
        if (this->inputs[this->selected_input_idx]->isActive()) {
            this->inputs[this->selected_input_idx]->end();
        }
        this->selected_input_idx = next_input;
        auto& input = *this->inputs[next_input];
        input.begin();
        if (this->on_input_changed) {
            this->on_input_changed(input);
        }
    }
};

InputManager::InputManager() : p_(std::make_unique<Impl>()) {}

InputManager::~InputManager() = default;

void InputManager::registerInput(std::unique_ptr<IAudioInput> input) {
    p_->inputs.push_back(std::move(input));
}

void InputManager::setOnInputChanged(std::function<void(IAudioInput&)> callback) {
    p_->on_input_changed = std::move(callback);
}

auto InputManager::select(AudioSourceType type) -> bool {
    for (size_t i = 0; i < p_->inputs.size(); i++) {
        if (p_->inputs[i]->type() == type) {
            p_->prepareInput(i);
            return true;
        }
    }
    return false;
}

void InputManager::selectNext() {
    if (p_->inputs.empty()) {
        log_i("No inputs to select, please register one first.");
        return;
    }
    uint8_t next_input = (p_->selected_input_idx + 1) % p_->inputs.size();
    p_->prepareInput(next_input);
}

auto InputManager::active() -> IAudioInput* {
    if (p_->inputs.empty()) {
        log_i("No active input, because no inputs are registered.");
        return nullptr;
    }
    return p_->inputs[p_->selected_input_idx].get();
}

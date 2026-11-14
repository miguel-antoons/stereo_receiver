#include "App.hpp"

#include <AudioTools/CoreAudio/Analysis/VolumeStream.h>
#include <AudioTools/CoreAudio/StreamCopy.h>
#include <esp32-hal-log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/idf_additions.h>
#include <freertos/projdefs.h>

#include <cstdint>

#include "app/InputManager.hpp"
#include "audio/inputs/BluetoothInput.hpp"
#include "audio/outputs/I2sStreamOutput.hpp"
#include "config/Config.hpp"
#include "controls/IControl.hpp"

struct App::Impl {
    std::unique_ptr<IAudioOutput> output;  // I2sStreamOutput (any I2S DAC)
    VolumeStream volume;                   // software volume, output = output_ stream
    StreamCopy copier;                     // pulls from the active input's stream
    InputManager inputs;
    std::vector<std::unique_ptr<IControl>> controls;
    bool muted{false};
    float volume_before_mute{0.0F};

    void setVolume(float volume) {
        if (volume > 0 && this->muted) {
            this->muted = false;
        }
        this->volume.setVolume(volume);
    }

    void setVolumeFromRemote(float volume) { this->setVolume(volume); };

    static void audioTask(void* self_ptr) {  // runs on core 0 forever
        Impl* self = static_cast<Impl*>(self_ptr);
        for (;;) {
            if (self->copier.copy() == 0) {
                vTaskDelay(1);  // no data available (e.g. BT peer disconnected)
            }
        }
    }

    static void uiTask(void* self_ptr) {  // runs on core 1 forever
        Impl* self = static_cast<Impl*>(self_ptr);
        for (;;) {
            for (auto& c : self->controls) c->poll();
            vTaskDelay(pdMS_TO_TICKS(DELAY_MS_M));
        }
    }
};

App::App() : p_(std::make_unique<Impl>()) {}

App::~App() = default;

void App::setup() {
    p_->output = std::make_unique<I2sStreamOutput>();  // any I2S DAC; volume is software-only
    if (!p_->output->begin()) {
        log_e("Output device failed to initialize. Restarting ...");
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS_M));
        ESP.restart();
    }

    p_->volume.setOutput(p_->output->stream());
    p_->volume.begin(audio_tools::AudioInfo{SAMPLE_RATE_44100, CHANNELS, BITS_PER_SAMPLE});
    setVolume(INITAL_GAIN);

    p_->inputs.setOnInputChanged([this](IAudioInput& input) {
        p_->copier.begin(p_->volume, input.stream());
    });
    auto bt_input = std::make_unique<BluetoothInput>();
    bt_input->setOnVolumeChanged([this](float volume) { p_->setVolumeFromRemote(volume); });
    p_->inputs.registerInput(std::move(bt_input));

    if (!p_->inputs.select(AudioSourceType::Bluetooth)) {
        log_e("Unable to select initial interface.");
    }

    // controls_.push_back(std::make_unique<RotaryControl>(...));
    for (auto& c : p_->controls) c->begin(*this);
}

void App::run() {
    if (int error = xTaskCreatePinnedToCore(
            Impl::audioTask, "audio", AUDIO_TASK_STACK_SIZE, p_.get(), AUDIO_TASK_PRIORITY, nullptr,
            0
        );
        error != pdPASS) {
        log_e("Error with code %d occured during pinning of audio task. Restarting ...", error);
        ESP.restart();
    }
    if (int error = xTaskCreatePinnedToCore(
            Impl::uiTask, "ui", UI_TASK_STACK_SIZE, p_.get(), UI_TASK_PRIORITY, nullptr, 1
        );
        error != pdPASS) {
        log_e("Error with code %d occured during pinning of UI task. Restarting ...", error);
        ESP.restart();
    }
}

void App::setVolume(float volume) {
    p_->setVolume(volume);
    if (auto* input = p_->inputs.active()) {
        input->setRemoteVolume(volume);
    }
}

void App::toggleMute() {
    if (p_->muted) {
        setVolume(p_->volume_before_mute);
        p_->muted = false;
    } else {
        p_->volume_before_mute = volume();
        setVolume(0.0F);
        p_->muted = true;
    }
}

auto App::volume() -> float { return p_->volume.volume(); }

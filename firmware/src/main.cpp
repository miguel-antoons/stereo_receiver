#include <esp32-hal-log.h>
#include <freertos/FreeRTOS.h>

#include "app/App.hpp"

constexpr int LOOP_WAIT_MS = 1000;

void setup() {
    log_i("Starting up BoomBox...");
    App* app = new App();
    app->setup();
    app->run();
}

void loop() { vTaskDelay(pdMS_TO_TICKS(LOOP_WAIT_MS)); }
#pragma once

#include <functional>

#include "esp32_camera.h"

// Local human-face wake for the cyber fish tank.
//
// The detector is deliberately gated by external power: on battery the task
// only polls the board's charger-detect signal and never grabs camera frames
// or runs inference. When plugged in, it samples frames while Xiaozhi is idle,
// requires repeated detections, and applies a presence latch plus cooldown so
// a person staying in front of the tank does not wake Xiaozhi repeatedly.
class FaceWake {
public:
    struct PowerState {
        bool external_power = false;
        int charger_ref_raw = 0;
    };

    using PowerCallback = std::function<PowerState()>;

    static FaceWake& GetInstance();

    void Start(Esp32Camera* camera, PowerCallback power_callback);

private:
    FaceWake() = default;
    static void TaskEntry(void* arg);
    void TaskLoop();

    Esp32Camera* camera_ = nullptr;
    PowerCallback power_callback_;
    bool started_ = false;
};

#include "face_wake.h"

#include <algorithm>
#include <cstdint>
#include <exception>
#include <memory>

#include <esp_log.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <human_face_detect.hpp>

#include "application.h"
#include "fish_tank.h"

#define TAG "FaceWake"

namespace {
constexpr int64_t kPowerStableUs = 2'000'000;
constexpr int64_t kWakeCooldownUs = 60'000'000;
constexpr int64_t kPresenceClearUs = 15'000'000;
constexpr int64_t kAutoSleepUs = 30'000'000;
constexpr int kRequiredConsecutiveFaces = 3;
constexpr float kMinimumFaceScore = 0.60f;
constexpr int kMinimumFaceBoxPx = 32;

int64_t NowUs() {
    return esp_timer_get_time();
}

bool IsUsableFace(const dl::detect::result_t& face) {
    if (face.score < kMinimumFaceScore || face.box.size() < 4) {
        return false;
    }
    const int width = face.box[2] - face.box[0];
    const int height = face.box[3] - face.box[1];
    if (width < kMinimumFaceBoxPx || height < kMinimumFaceBoxPx) {
        return false;
    }
    const float aspect = static_cast<float>(width) / static_cast<float>(height);
    return aspect >= 0.55f && aspect <= 1.80f;
}
}  // namespace

FaceWake& FaceWake::GetInstance() {
    static FaceWake instance;
    return instance;
}

void FaceWake::Start(Esp32Camera* camera, PowerCallback power_callback) {
    if (started_) {
        return;
    }
    camera_ = camera;
    power_callback_ = std::move(power_callback);
    started_ = true;

    // LVGL runs on core 1 at low priority; face inference is short and
    // sampled, so keep it there too rather than competing with the audio
    // input task on core 0.
    const BaseType_t result = xTaskCreatePinnedToCore(
        TaskEntry, "face_wake", 24 * 1024, this, 2, nullptr, 1);
    if (result != pdPASS) {
        ESP_LOGE(TAG, "Failed to create face-wake task");
        started_ = false;
    }
}

void FaceWake::TaskEntry(void* arg) {
    static_cast<FaceWake*>(arg)->TaskLoop();
    vTaskDelete(nullptr);
}

void FaceWake::TaskLoop() {
    std::unique_ptr<HumanFaceDetect> detector;
    bool detector_failed = false;
    bool logged_stack = false;
    bool logged_camera_unavailable = false;

    bool stable_external_power = false;
    bool candidate_external_power = false;
    int64_t candidate_since_us = NowUs();

    int consecutive_faces = 0;
    bool presence_latched = false;
    bool auto_sleep_armed = false;
    int64_t last_face_us = 0;
    int64_t last_wake_us = -kWakeCooldownUs;

    ESP_LOGI(TAG, "Face wake armed; waiting for stable external power");

    while (true) {
        const int64_t now_us = NowUs();
        const PowerState power = power_callback_ ? power_callback_() : PowerState{};

        if (power.external_power != candidate_external_power) {
            candidate_external_power = power.external_power;
            candidate_since_us = now_us;
        }

        // Asymmetric debounce: enabling requires 2s of stable external
        // power, but losing external power disables detection immediately
        // so it can never run (or trigger) on battery after unplugging.
        if (!power.external_power && stable_external_power) {
            stable_external_power = false;
            consecutive_faces = 0;
            presence_latched = false;
            auto_sleep_armed = false;
            logged_camera_unavailable = false;
            ESP_LOGI(TAG,
                     "External power removed (charger ref raw=%d); face detection disabled immediately",
                     power.charger_ref_raw);
        } else if (candidate_external_power && !stable_external_power &&
                   now_us - candidate_since_us >= kPowerStableUs) {
            stable_external_power = true;
            consecutive_faces = 0;
            presence_latched = false;
            auto_sleep_armed = false;
            logged_camera_unavailable = false;
            detector_failed = false;
            ESP_LOGI(TAG,
                     "External power stable (charger ref raw=%d); face detection enabled",
                     power.charger_ref_raw);
        }

        if (!stable_external_power) {
            // Battery mode: no frame grabs and no inference at all.
            vTaskDelay(pdMS_TO_TICKS(250));
            continue;
        }

        auto& app = Application::GetInstance();
        if (app.GetDeviceState() != kDeviceStateIdle) {
            // Pause while Xiaozhi is connecting/listening/speaking or using
            // the camera for a photo. This avoids camera conflicts and
            // prevents a face from interrupting an active conversation.
            consecutive_faces = 0;
            if (presence_latched || auto_sleep_armed) {
                last_face_us = now_us;
            }
            vTaskDelay(pdMS_TO_TICKS(500));
            continue;
        }

        if (detector_failed) {
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }

        bool face_found = false;
        float best_score = 0.0f;
        int best_width = 0;
        int best_height = 0;

        try {
            if (!detector) {
                detector = std::make_unique<HumanFaceDetect>();
                detector->set_score_thr(0.55f, 0);
                detector->set_score_thr(0.55f, 1);
                ESP_LOGI(TAG, "Local human-face detector created");
            }

            if (camera_ == nullptr) {
                if (!logged_camera_unavailable) {
                    ESP_LOGW(TAG, "Camera unavailable; face detection paused");
                    logged_camera_unavailable = true;
                }
                vTaskDelay(pdMS_TO_TICKS(1000));
                continue;
            }

            const bool frame_processed = camera_->WithLatestFrame(
                [&](const camera_fb_t* frame) {
                    if (frame == nullptr || frame->format != PIXFORMAT_RGB565 ||
                        frame->buf == nullptr || frame->width == 0 || frame->height == 0) {
                        return false;
                    }

                    dl::image::img_t image = {
                        .data = frame->buf,
                        .width = static_cast<uint16_t>(frame->width),
                        .height = static_cast<uint16_t>(frame->height),
                        .pix_type = dl::image::DL_IMAGE_PIX_TYPE_RGB565,
                    };

                    auto& faces = detector->run(image);
                    for (const auto& face : faces) {
                        if (!IsUsableFace(face)) {
                            continue;
                        }
                        face_found = true;
                        if (face.score > best_score) {
                            best_score = face.score;
                            best_width = face.box[2] - face.box[0];
                            best_height = face.box[3] - face.box[1];
                        }
                    }
                    return true;
                });

            if (!frame_processed) {
                if (!logged_camera_unavailable) {
                    ESP_LOGW(TAG, "No camera frame available; face detection paused");
                    logged_camera_unavailable = true;
                }
                consecutive_faces = 0;
                vTaskDelay(pdMS_TO_TICKS(1000));
                continue;
            }
            logged_camera_unavailable = false;

            if (!logged_stack) {
                logged_stack = true;
                ESP_LOGI(TAG, "Face-wake task stack high-water mark: %u bytes",
                         static_cast<unsigned>(uxTaskGetStackHighWaterMark(nullptr)));
            }
        } catch (const std::exception& e) {
            ESP_LOGE(TAG, "Face detector failed (%s); disabled until power is replugged", e.what());
            detector.reset();
            detector_failed = true;
            consecutive_faces = 0;
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        } catch (...) {
            ESP_LOGE(TAG, "Face detector failed; disabled until power is replugged");
            detector.reset();
            detector_failed = true;
            consecutive_faces = 0;
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }

        const int64_t after_detect_us = NowUs();
        if (face_found) {
            last_face_us = after_detect_us;
            consecutive_faces = std::min(consecutive_faces + 1, kRequiredConsecutiveFaces);

            const PowerState power_now = power_callback_ ? power_callback_() : PowerState{};
            if (consecutive_faces >= kRequiredConsecutiveFaces && !presence_latched &&
                after_detect_us - last_wake_us >= kWakeCooldownUs &&
                power_now.external_power &&
                app.GetDeviceState() == kDeviceStateIdle) {
                presence_latched = true;
                auto_sleep_armed = true;
                last_wake_us = after_detect_us;
                consecutive_faces = 0;

                ESP_LOGI(TAG,
                         "Human face confirmed (score=%.2f, box=%dx%d); waking fish and Xiaozhi",
                         best_score, best_width, best_height);
                FishTank::GetInstance().ComeHere();

                // Run the wake invocation on Xiaozhi's main task and check
                // idle again there, in case the user started talking or
                // pressed a button while detection was running.
                app.Schedule([this]() {
                    auto& application = Application::GetInstance();
                    const PowerState scheduled_power =
                        power_callback_ ? power_callback_() : PowerState{};
                    if (scheduled_power.external_power &&
                        application.GetDeviceState() == kDeviceStateIdle) {
                        application.WakeWordInvoke("你好小智");
                    }
                });
            }
        } else {
            consecutive_faces = 0;

            if (presence_latched && last_face_us > 0 &&
                after_detect_us - last_face_us >= kPresenceClearUs) {
                presence_latched = false;
                ESP_LOGI(TAG, "Face absent; presence latch cleared");
            }

            if (auto_sleep_armed && last_face_us > 0 &&
                after_detect_us - last_face_us >= kAutoSleepUs) {
                auto_sleep_armed = false;
                ESP_LOGI(TAG, "No face after wake session; fish going to sleep");
                FishTank::GetInstance().Sleep();
            }
        }

        // About 2.5 checks per second while plugged in and idle.
        vTaskDelay(pdMS_TO_TICKS(400));
    }
}

#pragma once
#include "sdkconfig.h"

#include <lvgl.h>
#include <functional>
#include <mutex>
#include <thread>
#include <memory>
#include <vector>

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include "camera.h"
#include "esp_camera.h"
#include "jpg/image_to_jpeg.h"

struct JpegChunk
{
    uint8_t *data;
    size_t len;
};

class Esp32Camera : public Camera
{
private:
    bool streaming_on_ = false;
    bool swap_bytes_enabled_ = true;  // Swap pixel byte order for RGB565, enabled by default
    std::string explain_url_;
    std::string explain_token_;
    std::thread encoder_thread_;
    camera_fb_t *current_fb_ = nullptr;
    uint8_t *encode_buf_ = nullptr;  // Buffer for JPEG encoding (with optional byte swap)
    size_t encode_buf_size_ = 0;
    // Serializes Capture() with local frame consumers such as face wake.
    // The callback below runs while this mutex is held, so a photo capture
    // cannot grab/return frame buffers in the middle of local inference.
    std::mutex frame_mutex_;

public:
    Esp32Camera(const camera_config_t &config);
    ~Esp32Camera();

    virtual void SetExplainUrl(const std::string &url, const std::string &token) override;
    virtual bool Capture() override;
    virtual bool SetHMirror(bool enabled) override;
    virtual bool SetVFlip(bool enabled) override;
    virtual bool SetSwapBytes(bool enabled) override;
    virtual std::string Explain(const std::string &question) override;

    // Grab the latest frame, pass it to a local consumer, then return it.
    // Returns false when the camera is unavailable or the consumer rejects
    // the frame. The frame pointer is only valid inside the callback.
    bool WithLatestFrame(const std::function<bool(const camera_fb_t*)>& consumer);
};

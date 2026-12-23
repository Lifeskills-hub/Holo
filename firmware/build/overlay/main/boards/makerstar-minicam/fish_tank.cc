#include "fish_tank.h"
#include "clown_sprite.h"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <esp_log.h>

// Single exact clownfish, 3D sprite rotation, XYZ swimming.
// Depth (z) changes size/brightness; heading selects 1 of 32 sprite angles;
// tail phase cycles 6 frames. Pure black bg, sharp plants, no bubbles.

static constexpr int kTankW = 240;
static constexpr int kTankH = 240;
static constexpr float kPi = 3.14159265f;

struct Pellet { float x, y; bool active; };
static Pellet pellets[8];

static float fx = 120, fy = 115, fz = 0.85f;       // z: 0 far .. 1 near
static float heading = 0;                            // degrees, 0 = right
static float target_heading = 0;
static float speed = 18;                             // px/s at z=1
static float phase = 0;
static float z_vel = 0;
static float wob = 1.7f;
static int mode = 0;          // 0 swim 1 come 2 hide 3 spin 4 sleep
static int mode_timer = 0;
static float spin_from = 0;

static float Rand01() { return (rand() % 1000) / 1000.0f; }
static float WrapDiff(float d) {
    while (d > 180) d -= 360;
    while (d < -180) d += 360;
    return d;
}

FishTank& FishTank::GetInstance() {
    static FishTank instance;
    return instance;
}

void FishTank::Init(lv_obj_t* parent) {
    if (canvas_ != nullptr) return;
    draw_buf_ = lv_draw_buf_create(kTankW, kTankH, LV_COLOR_FORMAT_RGB565, 0);
    if (draw_buf_ == nullptr) {
        ESP_LOGE("FishTank", "Canvas buffer allocation failed; tank disabled, Xiaozhi continues");
        return;
    }
    canvas_ = lv_canvas_create(parent);
    if (canvas_ == nullptr) {
        ESP_LOGE("FishTank", "Canvas creation failed; tank disabled, Xiaozhi continues");
        lv_draw_buf_destroy(draw_buf_);
        draw_buf_ = nullptr;
        return;
    }
    lv_canvas_set_draw_buf(canvas_, draw_buf_);
    lv_obj_set_size(canvas_, kTankW, kTankH);
    Layout(LV_HOR_RES, LV_VER_RES);
    lv_obj_set_style_pad_all(canvas_, 0, 0);
    lv_obj_set_style_border_width(canvas_, 0, 0);
    lv_obj_remove_flag(canvas_, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(canvas_, LV_OBJ_FLAG_CLICKABLE);
    timer_ = lv_timer_create(TimerCb, 50, this);  // 20 fps
    if (timer_ == nullptr) {
        ESP_LOGE("FishTank", "Timer creation failed; tank disabled, Xiaozhi continues");
        lv_obj_del(canvas_);
        canvas_ = nullptr;
        lv_draw_buf_destroy(draw_buf_);
        draw_buf_ = nullptr;
    }
}

void FishTank::Layout(int screen_width, int screen_height) {
    if (canvas_ == nullptr) return;
    // Centre the square tank in either orientation: portrait 240x320
    // gives (0,40); landscape 320x240 gives (40,0).
    lv_obj_set_pos(canvas_, (screen_width - kTankW) / 2, (screen_height - kTankH) / 2);
}

void FishTank::Feed() { std::lock_guard<std::mutex> lock(command_mutex_); commands_.push(1); }
void FishTank::ComeHere() { std::lock_guard<std::mutex> lock(command_mutex_); commands_.push(2); }
void FishTank::Hide() { std::lock_guard<std::mutex> lock(command_mutex_); commands_.push(3); }
void FishTank::Spin() { std::lock_guard<std::mutex> lock(command_mutex_); commands_.push(4); }
void FishTank::Sleep() { std::lock_guard<std::mutex> lock(command_mutex_); commands_.push(5); }
void FishTank::Wake() { std::lock_guard<std::mutex> lock(command_mutex_); commands_.push(6); }

void FishTank::SetVisible(bool visible) {
    visible_ = visible;
    if (canvas_ != nullptr) {
        if (visible) lv_obj_remove_flag(canvas_, LV_OBJ_FLAG_HIDDEN);
        else lv_obj_add_flag(canvas_, LV_OBJ_FLAG_HIDDEN);
    }
}

void FishTank::TimerCb(lv_timer_t* timer) {
    static_cast<FishTank*>(lv_timer_get_user_data(timer))->Tick();
}

void FishTank::Tick() {
    if (!visible_ || canvas_ == nullptr) return;
    frame_++;
    const float dt = 0.05f;
    float t = frame_ * dt;

    int cmd = 0;
    {
        std::lock_guard<std::mutex> lock(command_mutex_);
        if (!commands_.empty()) {
            cmd = commands_.front();
            commands_.pop();
        }
    }
    if (cmd != 0) {
        if (cmd == 1) {
            mode = 0;
            for (auto& p : pellets) {
                p.x = 80 + Rand01() * 80;
                p.y = 4 + Rand01() * 14;
                p.active = true;
            }
        } else if (cmd == 2) { mode = 1; mode_timer = 160; }
        else if (cmd == 3) { mode = 2; mode_timer = 160; }
        else if (cmd == 4) { mode = 3; mode_timer = 44; spin_from = heading; }
        else if (cmd == 5) { mode = 4; }
        else if (cmd == 6) { mode = 0; speed = 34; }
    }

    bool any_food = false;
    for (auto& p : pellets) if (p.active) {
        p.y += 0.55f;
        if (p.y > kTankH - 16) p.active = false; else any_food = true;
    }

    phase += dt * (mode == 4 ? 1.2f : 5.5f + speed * 0.12f);

    if (mode == 3) {  // spin: rotate heading 360 over ~2.2s
        float k = 1.0f - mode_timer / 44.0f;
        heading = spin_from + k * 360.0f;
        if (--mode_timer <= 0) { mode = 0; target_heading = heading; }
    } else if (mode == 4) {  // sleep: drift to plants, settle
        fx += (185 - fx) * 0.01f;
        fy += (185 - fy) * 0.01f;
        fz += (0.55f - fz) * 0.01f;
        heading += WrapDiff(180 - heading) * 0.02f;
    } else {
        if (mode == 1) {  // come: front and centre
            fz += (1.0f - fz) * 0.03f;
            fx += (120 - fx) * 0.02f;
            fy += (115 - fy) * 0.02f;
            target_heading = (fx < 120) ? 0 : 180;
            if (--mode_timer <= 0) mode = 0;
        } else if (mode == 2) {  // hide: far corner
            fz += (0.15f - fz) * 0.03f;
            fx += (45 - fx) * 0.015f;
            fy += (70 - fy) * 0.015f;
            if (--mode_timer <= 0) mode = 0;
        } else {
            if (Rand01() < dt * 0.14f) {
                static const float turns[] = {-150,-110,-70,70,110,150,180};
                target_heading = heading + turns[rand() % 7];
            }
            float margin = 52;
            if (fx < margin && cosf(heading * kPi / 180) < 0) target_heading = -35 + Rand01() * 70;
            if (fx > kTankW - margin && cosf(heading * kPi / 180) > 0) target_heading = 180 - 35 + Rand01() * 70;
            // depth drift while swimming
            z_vel += (Rand01() - 0.5f) * 0.002f;
            if (z_vel > 0.05f) z_vel = 0.05f;
            if (z_vel < -0.05f) z_vel = -0.05f;
            fz += sinf(heading * kPi / 180) * 0.10f * dt + z_vel * dt;
            if (fz < 0.12f) { fz = 0.12f; z_vel = fabsf(z_vel); }
            if (fz > 1.0f) { fz = 1.0f; z_vel = -fabsf(z_vel); }
        }
        if (any_food) {
            Pellet* best = nullptr; float bd = 1e9f;
            for (auto& p : pellets) if (p.active) {
                float d = (p.x - fx) * (p.x - fx) + (p.y - fy) * (p.y - fy);
                if (d < bd) { bd = d; best = &p; }
            }
            if (best) {
                target_heading = atan2f(-(best->y - fy), best->x - fx) * 180 / kPi;
                fy += (best->y - fy) * 0.03f;
                if (bd < 256) best->active = false;
            }
        }
        float diff = WrapDiff(target_heading - heading);
        float max_turn = 55 * dt;
        float step = diff * dt * 1.6f;
        if (step > max_turn) step = max_turn;
        if (step < -max_turn) step = -max_turn;
        heading += step;
        float target_speed = any_food ? 30 : 18;
        speed += (target_speed - speed) * 0.04f;
        float rad = heading * kPi / 180;
        fx += cosf(rad) * speed * (0.55f + 0.45f * fz) * dt;
        fy += sinf(t * 0.7f + wob) * 7 * dt;
        if (fy < 46) fy = 46;
        if (fy > 188) fy = 188;
        if (fx < 26) fx = 26;
        if (fx > kTankW - 26) fx = kTankW - 26;
    }
    Draw();
}

static void FillRect(lv_layer_t* layer, int x, int y, int w, int h, uint32_t rgb) {
    if (w <= 0 || h <= 0) return;
    lv_draw_rect_dsc_t dsc;
    lv_draw_rect_dsc_init(&dsc);
    dsc.bg_color = lv_color_hex(rgb);
    dsc.bg_opa = LV_OPA_COVER;
    dsc.radius = 0;
    lv_area_t area = {x, y, x + w - 1, y + h - 1};
    lv_draw_rect(layer, &dsc, &area);
}

static uint32_t ScaleColor(uint32_t rgb, float f) {
    int r = (int)(((rgb >> 16) & 0xFF) * f);
    int g = (int)(((rgb >> 8) & 0xFF) * f);
    int b = (int)((rgb & 0xFF) * f);
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    return (r << 16) | (g << 8) | b;
}

void FishTank::Draw() {
    lv_canvas_fill_bg(canvas_, lv_color_black(), LV_OPA_COVER);
    lv_layer_t layer;
    lv_canvas_init_layer(canvas_, &layer);
    float t = frame_ * 0.05f;

    // Sharp tapered plants, two layers.
    for (int layer_i = 0; layer_i < 2; layer_i++) {
        int n = layer_i == 0 ? 9 : 8;
        int hgt = layer_i == 0 ? 34 : 54;
        uint32_t col = layer_i == 0 ? 0x10BE46 : 0x28F05A;
        for (int i = 0; i < n; i++) {
            int bx = 12 + i * (216 / (n - 1)) + layer_i * 11;
            float sway = sinf(t * 1.0f + i * 1.4f + layer_i) * 3;
            for (int shoot = 0; shoot < 2; shoot++) {
                int hh = shoot ? hgt * 62 / 100 : hgt;
                for (int s = 0; s < hh; s += 3) {
                    float u = (float)s / hh;
                    int cx = bx + (shoot ? 5 : 0) + (int)(sway * u * u) + (shoot ? (int)(u * 4) : 0);
                    int half = (int)((shoot ? 1.9f : 2.6f) * powf(1 - u, 0.8f)) + 1;
                    FillRect(&layer, cx - half, kTankH - 2 - s - 3, half * 2, 3, col);
                }
            }
        }
    }

    for (auto& p : pellets) if (p.active) {
        FillRect(&layer, (int)p.x - 2, (int)p.y - 2, 5, 5, 0xD79B46);
    }

    // Decode current sprite frame (angle x tail phase) from RLE.
    float hnorm = fmodf(heading, 360.0f);
    if (hnorm < 0) hnorm += 360;
    int angle_idx = (int)lroundf(hnorm / 360.0f * 32) % 32;
    int phase_idx = (int)(phase / (2 * kPi) * 6) % 6;
    if (phase_idx < 0) phase_idx += 6;
    static uint8_t sprite[kClownW * kClownH];
    const uint8_t* src = kClownRle + kClownOffsets[angle_idx * 6 + phase_idx];
    int pos = 0;
    while (pos < kClownW * kClownH) {
        int run = *src++;
        uint8_t v = *src++;
        for (int i = 0; i < run && pos < kClownW * kClownH; i++) sprite[pos++] = v;
    }

    float scale = (1.15f + fz * 1.9f) * 0.7f;  // 30% smaller, as approved
    int dw = (int)(kClownW * scale), dh = (int)(kClownH * scale);
    int x0 = (int)(fx - dw / 2), y0 = (int)(fy - dh / 2);
    float bright = (0.45f + 0.55f * fz) * (mode == 4 ? 0.6f : 1.0f);
    for (int dy = 0; dy < dh; dy++) {
        int sy = dy * kClownH / dh;
        int run_x = -1; uint32_t run_col = 0;
        for (int dx = 0; dx <= dw; dx++) {
            uint32_t col = 0;
            if (dx < dw) {
                int sx = dx * kClownW / dw;
                uint8_t idx = sprite[sy * kClownW + sx];
                if (idx) col = ScaleColor(kClownPalette[idx], bright) | 0x01000000;
            }
            if (col != run_col) {
                if (run_col && run_x >= 0)
                    FillRect(&layer, x0 + run_x, y0 + dy, dx - run_x, 1, run_col & 0xFFFFFF);
                run_x = dx; run_col = col;
            }
        }
    }

    if (mode == 4) {  // Zzz
        for (int i = 0; i < 3; i++) {
            float zt = fmodf(t * 0.45f + i / 3.0f, 1.0f);
            int zx = (int)(fx + 30 + zt * 16);
            int zy = (int)(fy - 42 - zt * 34);
            int s = 4 + i * 3;
            uint32_t col = ScaleColor(0xAACDFF, 1 - zt);
            FillRect(&layer, zx - s / 2, zy - s / 2, s, 2, col);
            FillRect(&layer, zx - s / 2, zy + s / 2, s, 2, col);
            for (int k = 0; k < s; k++)
                FillRect(&layer, zx + s / 2 - k, zy - s / 2 + k, 2, 2, col);
        }
    }

    lv_canvas_finish_layer(canvas_, &layer);
    lv_obj_invalidate(canvas_);
}

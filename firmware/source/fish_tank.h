#pragma once
// 3D pixel clownfish tank for makerstar-minicam (240x320 ST7789, tank 240x240).
// Exact reference clownfish extruded to 3D: 32 angles x 6 tail phases,
// pre-rendered sprites (clown_sprite.h, palette + RLE). Pure black background.
#include <lvgl.h>
#include <mutex>
#include <queue>

class FishTank {
public:
    static FishTank& GetInstance();
    void Init(lv_obj_t* parent);
    void Feed();       // pellets drop, fish swims to eat
    void ComeHere();   // swim to front, big
    void Hide();       // swim away, small/dim
    void Spin();       // full 360 turn in place
    void Sleep();      // settle near plants, slow, dim, Zzz
    void Wake();       // wake up, burst of speed
    void SetVisible(bool visible);
    void Layout(int screen_width, int screen_height);

private:
    FishTank() = default;
    static void TimerCb(lv_timer_t* timer);
    void Tick();
    void Draw();

    lv_obj_t* canvas_ = nullptr;
    lv_draw_buf_t* draw_buf_ = nullptr;
    lv_timer_t* timer_ = nullptr;
    std::mutex command_mutex_;
    std::queue<int> commands_;  // 1 feed 2 come 3 hide 4 spin 5 sleep 6 wake
    bool visible_ = true;
    uint32_t frame_ = 0;
};

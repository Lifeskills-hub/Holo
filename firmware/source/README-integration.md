# Fish Tank + Xiaozhi AI — Integration

Keeps stock Xiaozhi AI (voice chat, wake word, camera vision, MCP tools).
Fish tank becomes the idle screen. BOOT button single-click feeds the fish.

## Files
Copy into `xiaozhi-esp32/main/boards/makerstar-minicam/`:
- `fish_tank.h`
- `fish_tank.cc`

Add `fish_tank.cc` to that board's sources in `main/CMakeLists.txt`
(board source list for makerstar-minicam).

## Patch 1 — start tank after display setup
In `makerstar_minicam.cc`, include and init after `InitializeLcdDisplay()`:

```cpp
#include "fish_tank.h"
// in constructor, after InitializeLcdDisplay() and backlight restore:
{
    DisplayLockGuard lock(display_);
    FishTank::GetInstance().Init(lv_screen_active());
}
```

## Patch 2 — button feeds fish (keep chat on long-press)
Replace `InitializeButtons()` body:

```cpp
void InitializeButtons() {
    boot_button_.OnClick([this]() {
        auto* display = GetMinicamDisplay();
        if (display != nullptr && display->IsSettingsMenuVisible()) {
            display->ActivateSelectedMenuItem();
            return;
        }
        FishTank::GetInstance().Feed();   // single click = feed
    });

    boot_button_.OnLongPress([this]() {
        Application::GetInstance().ToggleChatState();  // hold = talk to Xiaozhi
    });

    boot_button_.OnDoubleClick([this]() {
        ToggleSettingsMenu();             // double click = settings (unchanged)
    });
}
```

Wake word still starts chat hands-free; volume keys unchanged.

## Patch 3 (optional) — voice feeding via MCP
In `InitializeTools()`, next to `self.camera.capture`:

```cpp
mcp_server.AddTool("self.fishtank.feed",
    "Feed the fish in the cyber fish tank",
    PropertyList(),
    [](const PropertyList& properties) {
        FishTank::GetInstance().Feed();
        return true;
    });
```
Then saying "feed the fish" to Xiaozhi triggers it.

## Build
ESP-IDF 5.5.2, board makerstar-minicam, 2.8" config:
```
idf.py set-target esp32s3
idf.py build
idf.py -p COMx flash monitor
```
Keep seller .bin as restore path. Untested on hardware — build stock first,
flash, verify, then apply patches.

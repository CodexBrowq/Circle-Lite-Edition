#include "Bot.hpp"

#include <Prism/Log.hpp>

#include <cstdint>
#include <cstdio>
#include <cstdio>
#include <cstring>
#include <vector>
#include <fstream>

#ifdef _WIN32
#include <windows.h>
#include <windowsx.h>
#endif

namespace circle::bot {

namespace {

struct BotFrame {
    bool down1 = false; // left click (player 1)
    bool down2 = false; // right click (player 2)
};

struct MacroSlot {
    std::vector<BotFrame> frames;
};

constexpr int kSlotCount = 5;

MacroSlot g_slots[kSlotCount];
int       g_currentSlot = 0;
State     g_state       = State::Idle;
int       g_playbackIdx = 0;
int       g_frameCount  = 0;

HWND g_gdWindow = nullptr;

bool findGdWindow() {
    if (g_gdWindow) return true;

    const char* classNames[] = {
        "CEGLView",          // cocos2d-x window class
        "Qt5QWindowToolSaveBits",
        "GDI32HookClass",
        nullptr
    };

    for (int i = 0; classNames[i]; ++i) {
        g_gdWindow = FindWindowA(classNames[i], nullptr);
        if (g_gdWindow) return true;
    }

    // Fallback: find the foreground window (GD should be focused)
    char title[128];
    g_gdWindow = GetForegroundWindow();
    if (g_gdWindow && GetWindowTextA(g_gdWindow, title, sizeof(title)) > 0) {
        if (std::strstr(title, "Geometry Dash") ||
            std::strstr(title, "geometrydash") ||
            std::strstr(title, "Geometry")) {
            return true;
        }
    }

    // Last resort: get any visible top-level window
    g_gdWindow = FindWindowA(nullptr, "Geometry Dash");
    return g_gdWindow != nullptr;
}

void sendMouseInput(bool leftDown, bool rightDown) {
    if (!findGdWindow()) return;

    // Get cursor position for the input coordinates
    DWORD pos = GetMessagePos();
    int x = GET_X_LPARAM(pos);
    int y = GET_Y_LPARAM(pos);
    LPARAM lParam = MAKELPARAM(x, y);

    if (leftDown) {
        SendMessageA(g_gdWindow, WM_LBUTTONDOWN, MK_LBUTTON, lParam);
    } else {
        SendMessageA(g_gdWindow, WM_LBUTTONUP, 0, lParam);
    }

    if (rightDown) {
        SendMessageA(g_gdWindow, WM_RBUTTONDOWN, MK_RBUTTON, lParam);
    } else {
        SendMessageA(g_gdWindow, WM_RBUTTONUP, 0, lParam);
    }
}

} // namespace

void updateInput() {
    if (!findGdWindow()) return;

    switch (g_state) {
    case State::Recording: {
        if (g_currentSlot < 0 || g_currentSlot >= kSlotCount)
            break;

        BotFrame frame;
        frame.down1 = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        frame.down2 = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;

        g_slots[g_currentSlot].frames.push_back(frame);
        g_frameCount++;
        break;
    }
    case State::Playing: {
        if (g_currentSlot < 0 || g_currentSlot >= kSlotCount)
            break;

        auto& frames = g_slots[g_currentSlot].frames;
        if (g_playbackIdx >= static_cast<int>(frames.size())) {
            stopPlayback();
            break;
        }

        const BotFrame& frame = frames[g_playbackIdx];
        sendMouseInput(frame.down1, frame.down2);
        g_playbackIdx++;
        break;
    }
    default:
        break;
    }
}

void update() {
    updateInput();
}

void startRecording(int slot) {
    if (slot < 0 || slot >= kSlotCount) return;

    stopPlayback();
    g_state = State::Idle;

    g_currentSlot = slot;
    g_slots[slot].frames.clear();
    g_frameCount = 0;
    g_state = State::Recording;

    PRISM_LOG(Info, "[Bot] Recording started on slot %d", slot);
}

void stopRecording() {
    if (g_state != State::Recording) return;

    g_state = State::Idle;
    PRISM_LOG(Info, "[Bot] Recording stopped. %d frames recorded", g_frameCount);
}

void startPlayback(int slot) {
    if (slot < 0 || slot >= kSlotCount) return;

    stopRecording();
    g_state = State::Idle;

    if (g_slots[slot].frames.empty()) {
        PRISM_LOG(Warn, "[Bot] Slot %d is empty, nothing to play", slot);
        return;
    }

    g_currentSlot = slot;
    g_playbackIdx = 0;
    g_state = State::Playing;

    PRISM_LOG(Info, "[Bot] Playback started on slot %d (%zu frames)",
              slot, g_slots[slot].frames.size());
}

void stopPlayback() {
    if (g_state != State::Playing) return;

    g_state = State::Idle;

    // Release all buttons on stop
    sendMouseInput(false, false);

    PRISM_LOG(Info, "[Bot] Playback stopped");
}

void clearSlot(int slot) {
    if (slot < 0 || slot >= kSlotCount) return;

    if (g_state == State::Recording && g_currentSlot == slot)
        stopRecording();
    if (g_state == State::Playing && g_currentSlot == slot)
        stopPlayback();

    g_slots[slot].frames.clear();
    g_frameCount = 0;

    PRISM_LOG(Info, "[Bot] Slot %d cleared", slot);
}

void selectSlot(int slot) {
    if (slot < 0 || slot >= kSlotCount) return;
    g_currentSlot = slot;
}

bool saveMacro(int slot, const char* path) {
    if (slot < 0 || slot >= kSlotCount) return false;

    auto& frames = g_slots[slot].frames;
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        PRISM_LOG(Error, "[Bot] Failed to save macro to %s", path);
        return false;
    }

    int count = static_cast<int>(frames.size());
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (const auto& frame : frames) {
        uint8_t packed = 0;
        if (frame.down1) packed |= 0x01;
        if (frame.down2) packed |= 0x02;
        out.write(reinterpret_cast<const char*>(&packed), sizeof(packed));
    }

    PRISM_LOG(Info, "[Bot] Saved %d frames to %s", count, path);
    return true;
}

bool loadMacro(int slot, const char* path) {
    if (slot < 0 || slot >= kSlotCount) return false;

    std::ifstream in(path, std::ios::binary);
    if (!in) {
        PRISM_LOG(Error, "[Bot] Failed to load macro from %s", path);
        return false;
    }

    int count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (count <= 0 || count > 1000000) {
        PRISM_LOG(Error, "[Bot] Invalid macro file: %s", path);
        return false;
    }

    auto& frames = g_slots[slot].frames;
    frames.clear();
    frames.reserve(count);

    for (int i = 0; i < count; ++i) {
        uint8_t packed = 0;
        in.read(reinterpret_cast<char*>(&packed), sizeof(packed));

        BotFrame frame;
        frame.down1 = (packed & 0x01) != 0;
        frame.down2 = (packed & 0x02) != 0;
        frames.push_back(frame);
    }

    g_frameCount = count;
    PRISM_LOG(Info, "[Bot] Loaded %d frames from %s", count, path);
    return true;
}

int getCurrentSlot() {
    return g_currentSlot;
}

int getFrameCount(int slot) {
    if (slot < 0 || slot >= kSlotCount) return 0;
    return static_cast<int>(g_slots[slot].frames.size());
}

State getState() {
    return g_state;
}

} // namespace circle::bot

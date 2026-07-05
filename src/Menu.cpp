#include "Menu.hpp"
#include "Config.hpp"
#include "Noclip.hpp"
#include "UnlockIcons.hpp"
#include "Bot.hpp"

#include <imgui.h>
#include <string>
#include <vector>
#include <cstdio>

namespace circle::menu {

namespace {

using namespace circle::noclip;
using namespace circle::unlockIcons;
using namespace circle::bot;

MenuState g_state;

constexpr ImVec4 COL_BG       = ImVec4(0.08f, 0.08f, 0.12f, 0.94f);
constexpr ImVec4 COL_ACCENT   = ImVec4(0.64f, 0.32f, 0.94f, 1.00f);
constexpr ImVec4 COL_ACCENT_H = ImVec4(0.74f, 0.42f, 0.98f, 1.00f);
constexpr ImVec4 COL_TEXT     = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
constexpr ImVec4 COL_TEXT_DIM = ImVec4(0.60f, 0.60f, 0.70f, 1.00f);
constexpr ImVec4 COL_FRAME    = ImVec4(0.15f, 0.15f, 0.22f, 1.00f);
constexpr ImVec4 COL_FRAME_H  = ImVec4(0.25f, 0.20f, 0.35f, 1.00f);
constexpr ImVec4 COL_BUTTON   = ImVec4(0.50f, 0.25f, 0.75f, 0.80f);
constexpr ImVec4 COL_BUTTON_H = ImVec4(0.60f, 0.35f, 0.85f, 1.00f);
constexpr ImVec4 COL_BUTTON_A = ImVec4(0.40f, 0.20f, 0.65f, 1.00f);

constexpr float COL_W = 210.0f;
constexpr float COL_GAP = 6.0f;

struct ColumnDef {
    const char* title;
    float x;
};

void sectionHeader(const char* label) {
    ImGui::PushStyleColor(ImGuiCol_Text, COL_ACCENT);
    ImGui::TextUnformatted(label);
    ImGui::PopStyleColor();
    ImGui::Separator();
}

bool check(const char* label, bool* v) {
    return ImGui::Checkbox(label, v);
}

bool smallButton(const char* label) {
    ImGui::PushStyleColor(ImGuiCol_Button, COL_BUTTON);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, COL_BUTTON_H);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, COL_BUTTON_A);
    bool ret = ImGui::Button(label, ImVec2(ImGui::GetContentRegionAvail().x, 0));
    ImGui::PopStyleColor(3);
    return ret;
}

void drawPlayerColumn() {
    sectionHeader("Player");

    check("Noclip", &g_state.noclip);
    check("God Mode", &g_state.godMode);
    check("Practice Fix", &g_state.practiceFix);
    check("Safe Mode", &g_state.safeMode);
    check("No Death Effect", &g_state.noDeathEffect);

    if (g_state.noclip) {
        if (!noclip::isInstalled()) noclip::install();
        noclip::setEnabled(true);
    } else {
        noclip::setEnabled(false);
    }

    ImGui::Dummy(ImVec2(0, 6));

    if (smallButton("Unlock Icons")) {
        unlockIcons::unlockAll();
    }
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Permanently unlocks all icons,\ncolors, trails, and death effects.");
    }
}

void drawBypassColumn() {
    sectionHeader("Bypass");

    int fps = g_state.fpsBypass;
    if (ImGui::InputInt("FPS", &fps, 1, 60)) {
        if (fps < 30) fps = 30;
        if (fps > 999) fps = 999;
        g_state.fpsBypass = fps;
    }

    int tps = g_state.tpsBypass;
    if (ImGui::InputInt("TPS", &tps, 1, 60)) {
        if (tps < 30) tps = 30;
        if (tps > 999) tps = 999;
        g_state.tpsBypass = tps;
    }

    ImGui::SliderFloat("Speed", &g_state.speedhack, 0.1f, 5.0f, "%.2fx");

    ImGui::Dummy(ImVec2(0, 4));
    check("No Transition", &g_state.noTransition);
    check("No Respawn", &g_state.noRespawn);

    ImGui::Dummy(ImVec2(0, 6));

    if (smallButton("Copy Hack")) {
        // TODO: copy level to clipboard
    }
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Copy the current level to the clipboard.");
    }

    ImGui::SameLine();
    if (smallButton("Paste Hack")) {
        // TODO: paste level from clipboard
    }
}

void drawCreatorColumn() {
    sectionHeader("Creator");

    check("Show Triggers", &g_state.showPulse);
    check("Show Routes", &g_state.layoutMode);
    check("No Clip (edit)", &g_state.noDeathEffect);

    ImGui::Dummy(ImVec2(0, 6));

    if (smallButton("Verify Hack")) {
        // TODO: auto-verify level
    }

    if (ImGui::BeginChild("##creator_info", ImVec2(0, 60), true)) {
        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextWrapped("Creator hacks auto-detect\nwhen editing a level.");
        ImGui::PopStyleColor();
    }
    ImGui::EndChild();
}

void drawDisplayColumn() {
    sectionHeader("Display");

    check("Hitboxes", &g_state.showHitboxes);
    check("FPS Overlay", &g_state.showFpsOverlay);
    check("Show Pulse", &g_state.showPulse);
    check("Show HUD", &g_state.showHud);
    check("Layout Mode", &g_state.layoutMode);

    ImGui::Dummy(ImVec2(0, 4));

    if (ImGui::BeginChild("##display_info", ImVec2(0, 50), true)) {
        if (g_state.showFpsOverlay) {
            ImGui::Text("FPS: %.0f", ImGui::GetIO().Framerate);
        } else {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
            ImGui::Text("FPS overlay hidden");
            ImGui::PopStyleColor();
        }
    }
    ImGui::EndChild();
}

void drawBotColumn() {
    sectionHeader("Bot");

    ImGui::PushStyleColor(ImGuiCol_Button, g_state.botRecording ? ImVec4(0.8f, 0.1f, 0.1f, 1.0f) : COL_BUTTON);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, g_state.botRecording ? ImVec4(1.0f, 0.2f, 0.2f, 1.0f) : COL_BUTTON_H);
    if (ImGui::Button(g_state.botRecording ? "REC" : "Record", ImVec2(60, 0))) {
        if (g_state.botRecording) {
            bot::stopRecording();
            g_state.botRecording = false;
        } else {
            g_state.botSlot = bot::getCurrentSlot();
            bot::startRecording(g_state.botSlot);
            g_state.botRecording = true;
            g_state.botPlaying = false;
        }
    }
    ImGui::PopStyleColor(2);

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, g_state.botPlaying ? ImVec4(0.1f, 0.8f, 0.1f, 1.0f) : COL_BUTTON);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, g_state.botPlaying ? ImVec4(0.2f, 1.0f, 0.2f, 1.0f) : COL_BUTTON_H);
    if (ImGui::Button(g_state.botPlaying ? "PLY" : "Play", ImVec2(60, 0))) {
        if (g_state.botPlaying) {
            bot::stopPlayback();
            g_state.botPlaying = false;
        } else {
            g_state.botSlot = bot::getCurrentSlot();
            bot::startPlayback(g_state.botSlot);
            g_state.botPlaying = true;
            g_state.botRecording = false;
        }
    }
    ImGui::PopStyleColor(2);

    ImGui::SameLine();
    if (ImGui::Button("Stop", ImVec2(ImGui::GetContentRegionAvail().x, 0))) {
        if (g_state.botRecording) {
            bot::stopRecording();
            g_state.botRecording = false;
        }
        if (g_state.botPlaying) {
            bot::stopPlayback();
            g_state.botPlaying = false;
        }
    }

    if (ImGui::Button("Clear", ImVec2(ImGui::GetContentRegionAvail().x * 0.48f, 0))) {
        bot::clearSlot(g_state.botSlot);
        g_state.botFrame = 0;
    }

    ImGui::SameLine();

    char slotLabel[32];
    std::snprintf(slotLabel, sizeof(slotLabel), "Slot %d", g_state.botSlot);

    int slot = g_state.botSlot;
    if (ImGui::SliderInt(slotLabel, &slot, 0, 4)) {
        if (g_state.botRecording) {
            bot::stopRecording();
            g_state.botRecording = false;
        }
        if (g_state.botPlaying) {
            bot::stopPlayback();
            g_state.botPlaying = false;
        }
        g_state.botSlot = slot;
        bot::selectSlot(slot);
    }

    ImGui::Dummy(ImVec2(0, 4));

    if (smallButton("Save Macro")) {
        char path[64];
        std::snprintf(path, sizeof(path), "macro_%d.macro", g_state.botSlot);
        bot::saveMacro(g_state.botSlot, path);
    }
    ImGui::SameLine();
    if (smallButton("Load Macro")) {
        char path[64];
        std::snprintf(path, sizeof(path), "macro_%d.macro", g_state.botSlot);
        bot::loadMacro(g_state.botSlot, path);
    }

    if (ImGui::BeginChild("##bot_status", ImVec2(0, 40), true)) {
        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);

        const char* status = "Idle";
        if (g_state.botRecording) status = "Recording...";
        if (g_state.botPlaying)   status = "Playing...";

        int total = bot::getFrameCount(g_state.botSlot);
        ImGui::Text("Status: %s", status);
        if (total > 0) {
            ImGui::Text("Frames: %d", total);
        }
        ImGui::PopStyleColor();
    }
    ImGui::EndChild();
}

void drawConfigColumn() {
    sectionHeader("Config");

    if (smallButton("Save Config")) {
        circle::config::save(g_state);
    }
    ImGui::SameLine();
    if (smallButton("Load Config")) {
        circle::config::load(g_state);
    }

    ImGui::Dummy(ImVec2(0, 6));

    ImGui::SliderInt("CP Slot", &g_state.checkpointSlot, 0, 3);
    if (smallButton("Save (F5)")) {
        // TODO
    }
    if (smallButton("Load (F6)")) {
        // TODO
    }

    ImGui::Dummy(ImVec2(0, 6));

    if (ImGui::BeginChild("##hotkeys", ImVec2(0, 120), true)) {
        sectionHeader("Hotkeys");
        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::Text("Tab      Toggle Menu");
        ImGui::Text("F5       Save CP");
        ImGui::Text("F6       Load CP");
        ImGui::PopStyleColor();
    }
    ImGui::EndChild();

    ImGui::Dummy(ImVec2(0, 4));

    ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
    ImGui::TextDisabled("Circle Lite v0.2.0\nFor PrismLoader");
    ImGui::PopStyleColor();
}

void positionWindows() {
    ImGuiViewport* vp = ImGui::GetMainViewport();
    float totalW = 6.0f * COL_W + 5.0f * COL_GAP;
    float startX = (vp->Size.x - totalW) * 0.5f;
    if (startX < 10.0f) startX = 10.0f;

    ColumnDef cols[6] = {
        { "Player",  startX },
        { "Bypass",  startX + 1.0f * (COL_W + COL_GAP) },
        { "Creator", startX + 2.0f * (COL_W + COL_GAP) },
        { "Display", startX + 3.0f * (COL_W + COL_GAP) },
        { "Bot",     startX + 4.0f * (COL_W + COL_GAP) },
        { "Config",  startX + 5.0f * (COL_W + COL_GAP) },
    };

    for (int i = 0; i < 6; ++i) {
        ImGui::SetNextWindowPos(ImVec2(cols[i].x, vp->Pos.y + 30.0f), ImGuiCond_Once);
        ImGui::SetNextWindowSize(ImVec2(COL_W, vp->Size.y - 60.0f), ImGuiCond_Once);
        ImGui::SetNextWindowSizeConstraints(ImVec2(COL_W, 200), ImVec2(COL_W, vp->Size.y - 30.0f));
    }
}

} // namespace

void applyStyle() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowPadding     = ImVec2(8, 8);
    s.FramePadding      = ImVec2(4, 3);
    s.ItemSpacing       = ImVec2(4, 3);
    s.ItemInnerSpacing  = ImVec2(4, 2);
    s.IndentSpacing     = 12.0f;
    s.ScrollbarSize     = 10.0f;
    s.GrabMinSize       = 8.0f;
    s.WindowBorderSize  = 0.0f;
    s.FrameBorderSize   = 0.0f;
    s.PopupBorderSize   = 0.0f;
    s.WindowRounding    = 4.0f;
    s.FrameRounding     = 3.0f;
    s.GrabRounding      = 3.0f;
    s.ScrollbarRounding = 3.0f;

    ImVec4* c = s.Colors;
    c[ImGuiCol_WindowBg]          = COL_BG;
    c[ImGuiCol_TitleBg]           = COL_FRAME;
    c[ImGuiCol_TitleBgActive]     = ImVec4(0.12f, 0.12f, 0.18f, 1.00f);
    c[ImGuiCol_Border]            = ImVec4(0.20f, 0.20f, 0.30f, 1.00f);
    c[ImGuiCol_FrameBg]           = COL_FRAME;
    c[ImGuiCol_FrameBgHovered]    = COL_FRAME_H;
    c[ImGuiCol_FrameBgActive]     = COL_ACCENT;
    c[ImGuiCol_Text]              = COL_TEXT;
    c[ImGuiCol_TextDisabled]      = ImVec4(0.50f, 0.50f, 0.60f, 1.00f);
    c[ImGuiCol_CheckMark]         = COL_ACCENT;
    c[ImGuiCol_SliderGrab]        = COL_ACCENT;
    c[ImGuiCol_SliderGrabActive]  = COL_ACCENT_H;
    c[ImGuiCol_Button]            = COL_BUTTON;
    c[ImGuiCol_ButtonHovered]     = COL_BUTTON_H;
    c[ImGuiCol_ButtonActive]      = COL_BUTTON_A;
    c[ImGuiCol_Header]            = COL_FRAME_H;
    c[ImGuiCol_HeaderHovered]     = COL_ACCENT;
    c[ImGuiCol_HeaderActive]      = COL_ACCENT_H;
    c[ImGuiCol_ScrollbarBg]       = COL_BG;
    c[ImGuiCol_ScrollbarGrab]     = COL_FRAME_H;
    c[ImGuiCol_ScrollbarGrabHovered]  = COL_ACCENT;
    c[ImGuiCol_ScrollbarGrabActive]   = COL_ACCENT_H;
    c[ImGuiCol_ResizeGrip]        = COL_FRAME_H;
    c[ImGuiCol_ResizeGripHovered] = COL_ACCENT;
    c[ImGuiCol_ResizeGripActive]  = COL_ACCENT_H;
    c[ImGuiCol_Separator]         = ImVec4(0.25f, 0.20f, 0.35f, 1.00f);
    c[ImGuiCol_TitleBgCollapsed]  = COL_BG;
    c[ImGuiCol_PopupBg]           = COL_BG;
}

void draw() {
    applyStyle();
    positionWindows();

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse
                           | ImGuiWindowFlags_NoTitleBar
                           | ImGuiWindowFlags_AlwaysVerticalScrollbar;

    void (*drawFuncs[6])() = {
        drawPlayerColumn,
        drawBypassColumn,
        drawCreatorColumn,
        drawDisplayColumn,
        drawBotColumn,
        drawConfigColumn,
    };

    const char* titles[6] = {
        "Player", "Bypass", "Creator", "Display", "Bot", "Config"
    };

    for (int i = 0; i < 6; ++i) {
        char id[32];
        std::snprintf(id, sizeof(id), "##col_%s", titles[i]);

        ImGui::Begin(id, nullptr, flags);

        ImGui::PushStyleColor(ImGuiCol_Text, COL_ACCENT);
        ImGui::TextUnformatted(titles[i]);
        ImGui::PopStyleColor();

        drawFuncs[i]();

        ImGui::End();
    }
}

} // namespace circle::menu

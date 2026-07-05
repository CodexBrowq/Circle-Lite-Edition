#include "Menu.hpp"
#include "Config.hpp"

#include <imgui.h>

namespace circle::menu {

namespace {

MenuState g_state;

void drawPlayerTab() {
    ImGui::TextDisabled("Practice checkpoints (local only)");
    ImGui::SliderInt("Slot", &g_state.checkpointSlot, 0, 3);
    ImGui::SameLine();
    if (ImGui::Button("Save (F5)")) {
        // TODO: call into your checkpoint save function, e.g.
        // prism_tools::saveCheckpoint(g_state.checkpointSlot);
    }
    ImGui::SameLine();
    if (ImGui::Button("Load (F6)")) {
        // TODO: prism_tools::loadCheckpoint(g_state.checkpointSlot);
    }

    ImGui::Separator();
    ImGui::TextWrapped(
        "Gameplay-affecting tools (noclip, speedhack, macros) aren't in "
        "this menu -- they're excluded on purpose. See the project README.");
}

void drawRenderTab() {
    if (ImGui::Checkbox("Show hitboxes", &g_state.showHitboxes)) {
        // TODO: wire to the real hitbox draw hook once you've resolved it.
    }
    ImGui::Checkbox("FPS overlay", &g_state.showFpsOverlay);
}

void drawConfigTab() {
    if (ImGui::Button("Save config")) {
        circle::config::save(g_state);
    }
    ImGui::SameLine();
    if (ImGui::Button("Load config")) {
        circle::config::load(g_state);
    }
    ImGui::TextDisabled("Config is stored next to circle_lite.dll");
}

} // namespace

void draw() {
    ImGui::SetNextWindowSize(ImVec2(420, 320), ImGuiCond_FirstUseEver);
    ImGui::Begin("Circle Lite", nullptr, ImGuiWindowFlags_NoCollapse);

    if (ImGui::BeginTabBar("circle_tabs")) {
        if (ImGui::BeginTabItem("Player")) {
            drawPlayerTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Render")) {
            drawRenderTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Config")) {
            drawConfigTab();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    if (g_state.showFpsOverlay) {
        ImGui::Separator();
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    }

    ImGui::End();
}

} // namespace circle::menu

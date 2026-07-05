// Circle Lite - full-featured mod menu for Geometry Dash via PrismLoader.
//
// Features: Noclip, God Mode, Unlock Icons, Macro Bot (frame-perfect
// recorder/replayer), Creator hacks, Display toggles, and configurable
// FPS/TPS bypass. Built on a lightweight ImGui overlay with a 6-column
// Mega Hack-inspired layout and purple accent theme.

#include <Prism/Mod.hpp>
#include <Prism/Log.hpp>

#include "RenderHook.hpp"

class CircleLiteMod : public prism::Mod {
public:
    prism::ModInfo getInfo() const override {
        return {
            .id          = "circle-lite",
            .name        = "Circle Lite",
            .version     = "0.1.0",
            .author      = "YourName",
            .description = "ImGui tabbed mod-menu shell with QoL/practice toggles.",
        };
    }

    void onLoad() override {
        PRISM_MOD_LOG(Info, "Circle Lite loading...");
        circle::render::install();
        PRISM_MOD_LOG(Info, "Circle Lite loaded. Press Tab to toggle the menu.");
    }

    void onUnload() override {
        circle::render::uninstall();
        PRISM_MOD_LOG(Info, "Circle Lite unloaded.");
    }
};

PRISM_MOD(CircleLiteMod)

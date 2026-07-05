// Circle Lite - a lightweight ImGui-based tabbed mod-menu shell for
// PrismLoader.
//
// This provides the overlay/menu *infrastructure* (render hook, input
// routing, tab layout, config persistence) that mod menus like Circle/
// Eclipse/Rift are built on top of. What's deliberately NOT here: noclip,
// speedhack, click-between-frames, or any macro/clickbot tooling. Those
// exist specifically to fake level completions, which is why the GD
// community treats hacked runs as bannable -- so this menu only ever
// exposes local, practice-scoped toggles (checkpoints, hitbox display,
// FPS counter). See README.md for the reasoning and for where to extend
// this safely.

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
        PRISM_MOD_LOG(Info, "Circle Lite loaded. Press Insert to toggle the menu.");
    }

    void onUnload() override {
        circle::render::uninstall();
        PRISM_MOD_LOG(Info, "Circle Lite unloaded.");
    }
};

PRISM_MOD(CircleLiteMod)

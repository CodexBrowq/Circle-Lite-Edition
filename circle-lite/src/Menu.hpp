#pragma once

namespace circle::menu {

// All state here is QoL/practice-scoped on purpose -- see project README
// for why gameplay-affecting toggles (noclip/speedhack/etc.) aren't part
// of this menu.
struct MenuState {
    bool showHitboxes   = false;
    bool showFpsOverlay = true;
    int  checkpointSlot = 0;
};

// Called once per frame (only while the overlay is open) from RenderHook.
// Draws the tabbed window and all category contents.
void draw();

} // namespace circle::menu

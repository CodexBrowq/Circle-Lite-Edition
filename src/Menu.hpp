#pragma once

namespace circle::menu {

struct MenuState {
    // Player
    bool noclip       = false;
    bool godMode      = false;
    bool practiceFix  = false;
    bool safeMode     = false;
    bool noDeathEffect = false;

    // Bypass
    int   fpsBypass   = 240;
    int   tpsBypass   = 240;
    float speedhack   = 1.0f;
    bool  noTransition = false;
    bool  noRespawn   = false;

    // Display
    bool showHitboxes   = false;
    bool showFpsOverlay = true;
    bool showPulse      = false;
    bool showHud        = true;
    bool layoutMode     = false;

    // Bot
    bool  botRecording = false;
    bool  botPlaying   = false;
    int   botSlot      = 0;
    int   botFrame     = 0;

    // Config
    int checkpointSlot = 0;
};

void draw();
void applyStyle();

} // namespace circle::menu

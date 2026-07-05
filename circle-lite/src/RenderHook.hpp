#pragma once
#include <windows.h>

namespace circle::render {

// Installs the wglSwapBuffers hook and sets everything up so ImGui draws
// on top of GD's OpenGL output. Safe to call once from the mod's onLoad;
// actual ImGui context creation happens lazily on the first swap, once we
// have a real HWND/HDC to attach to.
void install();

// Reverts the hook and tears down ImGui. Call from onUnload.
void uninstall();

// Whether the overlay (and therefore input capture) is currently visible.
// Toggled internally on the configured hotkey (default: Insert).
bool isMenuOpen();

} // namespace circle::render

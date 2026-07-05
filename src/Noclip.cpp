#include "Noclip.hpp"
#include "Memory.hpp"
#include "Menu.hpp"

#include <Prism/Hook.hpp>
#include <Prism/Log.hpp>

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace circle::noclip {

namespace {

bool g_installed = false;
bool g_enabled = false;

prism::HookHandle g_destroyPlayerHook{};
uintptr_t g_destroyPlayerAddr = 0;

// GD 2.2081 x64 known offsets
// PlayLayer::destroyPlayer offset from GD module base
constexpr uintptr_t kDestroyPlayerOffset = 0x3b39d0;

// Alternative: pattern for PlayLayer::destroyPlayer
// Function prologue for GD 2.2081 x64
// Format: hex pairs with ?? for wildcards, space separated
constexpr const char* kDestroyPlayerPattern =
    "40 55 53 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 ?? ?? ?? ??";

bool findDestroyPlayer() {
    auto gdBase = circle::memory::findGdBase();
    if (!gdBase.has_value()) {
        PRISM_LOG(Error, "[Noclip] Could not find GD module base");
        return false;
    }

    // Try pattern scan first
    auto pat = circle::memory::Pattern::fromHex(kDestroyPlayerPattern);
    auto addr = circle::memory::scanPattern(pat, *gdBase, 0x800000);
    if (addr.has_value()) {
        g_destroyPlayerAddr = *addr;
        PRISM_LOG(Info, "[Noclip] Found PlayLayer::destroyPlayer via pattern at 0x%llx",
                  (unsigned long long)*addr);
        return true;
    }

    // Fallback: use known offset
    g_destroyPlayerAddr = *gdBase + kDestroyPlayerOffset;
    PRISM_LOG(Warn, "[Noclip] Using known offset for PlayLayer::destroyPlayer at 0x%llx",
              (unsigned long long)g_destroyPlayerAddr);
    return true;
}

using DestroyPlayerFn = void(*)(void* playLayer, void* playerObject);
DestroyPlayerFn originalDestroyPlayer = nullptr;

void destroyPlayerDetour(void* playLayer, void* playerObject) {
    if (g_enabled) {
        return;
    }
    if (originalDestroyPlayer) {
        originalDestroyPlayer(playLayer, playerObject);
    }
}

} // namespace

bool install() {
    if (g_installed) return true;

    if (!findDestroyPlayer()) {
        return false;
    }

    bool ok = prism::hook(
        reinterpret_cast<void*>(g_destroyPlayerAddr),
        reinterpret_cast<void*>(destroyPlayerDetour),
        &g_destroyPlayerHook
    );

    if (!ok) {
        PRISM_LOG(Error, "[Noclip] Failed to hook");
        return false;
    }

    originalDestroyPlayer =
        reinterpret_cast<DestroyPlayerFn>(g_destroyPlayerHook.trampoline);

    g_installed = true;
    PRISM_LOG(Info, "[Noclip] Hook installed");
    return true;
}

void uninstall() {
    if (!g_installed) return;
    if (g_destroyPlayerHook.target) {
        prism::unhook(&g_destroyPlayerHook);
    }
    g_installed = false;
    g_enabled = false;
    originalDestroyPlayer = nullptr;
    g_destroyPlayerAddr = 0;
    std::memset(&g_destroyPlayerHook, 0, sizeof(g_destroyPlayerHook));
}

bool isInstalled() {
    return g_installed;
}

void setEnabled(bool en) {
    g_enabled = en;
}

bool isEnabled() {
    return g_enabled;
}

} // namespace circle::noclip

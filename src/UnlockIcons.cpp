#include "UnlockIcons.hpp"
#include "Memory.hpp"

#include <Prism/Log.hpp>
#include <cstdint>
#include <cstring>

namespace circle::unlockIcons {

namespace {

// Known offset for GameManager::sharedState from GD base (GD 2.2081 x64)
constexpr uintptr_t kSharedStateOffset = 0x17b4a0;

// Known offsets for unlock toggle functions (GD 2.206 x64 — unverified for 2.2081)
constexpr uintptr_t kToggleIconUnlockedOffset   = 0x1B1F90;
constexpr uintptr_t kToggleColorUnlockedOffset  = 0x1B2000;
constexpr uintptr_t kToggleDeathUnlockedOffset  = 0x1B2070;
constexpr uintptr_t kSaveDataOffset             = 0x1B2130;

// Max icon IDs for each category
constexpr int MAX_CUBES      = 200;
constexpr int MAX_SHIPS      = 100;
constexpr int MAX_BALLS      = 100;
constexpr int MAX_UFO        = 100;
constexpr int MAX_WAVE       = 100;
constexpr int MAX_ROBOT      = 100;
constexpr int MAX_SPIDER     = 100;
constexpr int MAX_SWING      = 100;
constexpr int MAX_JETPACK    = 50;
constexpr int MAX_COLORS     = 200;
constexpr int MAX_DEATH_EFFECTS = 50;

// Function pointer types
using SharedStateFn = void* (*)();
using ToggleFunc    = void (*)(void* gm, int id, bool unlock);
using SaveFunc      = void (*)(void* gm);

void* g_gameManager = nullptr;
SharedStateFn g_sharedStateFn = nullptr;
ToggleFunc    g_toggleIcon    = nullptr;
ToggleFunc    g_toggleColor   = nullptr;
ToggleFunc    g_toggleDeath   = nullptr;
SaveFunc      g_saveData      = nullptr;

bool resolveFunctions() {
    auto gdBase = circle::memory::findGdBase();
    if (!gdBase.has_value()) {
        PRISM_LOG(Error, "[UnlockIcons] Could not find GD base address");
        return false;
    }

    g_sharedStateFn = reinterpret_cast<SharedStateFn>(*gdBase + kSharedStateOffset);
    g_toggleIcon    = reinterpret_cast<ToggleFunc>(*gdBase + kToggleIconUnlockedOffset);
    g_toggleColor   = reinterpret_cast<ToggleFunc>(*gdBase + kToggleColorUnlockedOffset);
    g_toggleDeath   = reinterpret_cast<ToggleFunc>(*gdBase + kToggleDeathUnlockedOffset);
    g_saveData      = reinterpret_cast<SaveFunc>(*gdBase + kSaveDataOffset);

    // Verify they look like real code (first byte should be 0x40-0x55 or similar push/mov)
    auto verifyFunc = [](void* addr) -> bool {
        if (!addr) return false;
        auto firstByte = *reinterpret_cast<uint8_t*>(addr);
        // Common function prologue bytes
        return (firstByte == 0x40 || firstByte == 0x48 || firstByte == 0x55 ||
                firstByte == 0x53 || firstByte == 0x56 || firstByte == 0x57 ||
                firstByte == 0xE9 || firstByte == 0xCC);
    };

    if (!verifyFunc(reinterpret_cast<void*>(g_sharedStateFn))) {
        PRISM_LOG(Warn, "[UnlockIcons] sharedState doesn't look right at 0x%llx",
                  (unsigned long long)*gdBase + kSharedStateOffset);
        return false;
    }

    return true;
}

} // namespace

bool unlockAll() {
    if (!g_gameManager) {
        if (!resolveFunctions()) {
            PRISM_LOG(Error, "[UnlockIcons] Failed to resolve GameManager functions");
            return false;
        }

        g_gameManager = g_sharedStateFn();
        if (!g_gameManager) {
            PRISM_LOG(Error, "[UnlockIcons] GameManager::sharedState returned null");
            return false;
        }
    }

    PRISM_LOG(Info, "[UnlockIcons] Unlocking all...");

    // Unlock all icons
    if (g_toggleIcon) {
        // Cubes
        for (int i = 0; i < MAX_CUBES; ++i)
            g_toggleIcon(g_gameManager, i, true);

        // Ships (start at offset 200)
        for (int i = 0; i < MAX_SHIPS; ++i)
            g_toggleIcon(g_gameManager, 200 + i, true);

        // Balls (start at offset 300)
        for (int i = 0; i < MAX_BALLS; ++i)
            g_toggleIcon(g_gameManager, 300 + i, true);

        // UFOs (start at offset 400)
        for (int i = 0; i < MAX_UFO; ++i)
            g_toggleIcon(g_gameManager, 400 + i, true);

        // Waves (start at offset 500)
        for (int i = 0; i < MAX_WAVE; ++i)
            g_toggleIcon(g_gameManager, 500 + i, true);

        // Robots (start at offset 600)
        for (int i = 0; i < MAX_ROBOT; ++i)
            g_toggleIcon(g_gameManager, 600 + i, true);

        // Spiders (start at offset 700)
        for (int i = 0; i < MAX_SPIDER; ++i)
            g_toggleIcon(g_gameManager, 700 + i, true);

        // Swings (start at offset 800)
        for (int i = 0; i < MAX_SWING; ++i)
            g_toggleIcon(g_gameManager, 800 + i, true);

        // Jetpacks (start at offset 900)
        for (int i = 0; i < MAX_JETPACK; ++i)
            g_toggleIcon(g_gameManager, 900 + i, true);

        PRISM_LOG(Info, "[UnlockIcons] Icons unlocked");
    }

    // Unlock all colors
    if (g_toggleColor) {
        // Color 1 (base)
        for (int i = 0; i < MAX_COLORS; ++i)
            g_toggleColor(g_gameManager, i, true);

        // Color 2 (secondary)
        for (int i = 0; i < MAX_COLORS; ++i)
            g_toggleColor(g_gameManager, 200 + i, true);

        // Glow color
        for (int i = 0; i < MAX_COLORS; ++i)
            g_toggleColor(g_gameManager, 400 + i, true);

        PRISM_LOG(Info, "[UnlockIcons] Colors unlocked");
    }

    // Unlock all death effects
    if (g_toggleDeath) {
        for (int i = 0; i < MAX_DEATH_EFFECTS; ++i)
            g_toggleDeath(g_gameManager, i, true);

        PRISM_LOG(Info, "[UnlockIcons] Death effects unlocked");
    }

    // Save to make permanent
    if (g_saveData) {
        g_saveData(g_gameManager);
        PRISM_LOG(Info, "[UnlockIcons] Saved game data");
    }

    PRISM_LOG(Info, "[UnlockIcons] All items unlocked permanently!");
    return true;
}

} // namespace circle::unlockIcons

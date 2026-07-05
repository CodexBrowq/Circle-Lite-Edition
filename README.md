# Circle Lite

An ImGui-based tabbed mod-menu shell for PrismLoader -- the kind of overlay
framework that mod menus like Circle, Eclipse, and Rift are built on top of.

## What this is

- A generic `wglSwapBuffers` hook (via MinHook) that draws an ImGui overlay
  on top of GD's OpenGL output. This isn't GD-specific -- it's the same
  technique used by FPS overlays, streaming capture tools, etc.
- Input routing (WndProc hook) so the menu can capture mouse/keyboard while
  open, and release it back to the game when closed.
- A tabbed layout (`Player` / `Render` / `Config`) with a couple of
  practice-scoped toggles wired in, matching the checkpoint/hitbox features
  from the `prism-tools` mod.
- Simple config persistence to `circle_lite.ini`.

Press **Insert** in-game to toggle the menu.

## What this deliberately is NOT

This is not a hack client. Noclip, speedhack, click-between-frames, and
macro/clickbot tooling are not included and won't be added to this project.
Those features exist specifically to fake level completions, which is why
the GD community treats hacked runs as bannable and strips them from
leaderboards -- that holds regardless of which loader (Geode, PrismLoader,
whatever) the menu is built on. If that's what you're after, this isn't
the base to build it on.

What *is* fair game to add here: more practice/QoL toggles, visual
customization, editor tooling, HUD info displays -- anything local that
doesn't touch level-completion or leaderboard state.

## Building

Requires network access at configure time (CMake `FetchContent` pulls
Dear ImGui v1.90.9 and MinHook v1.3.3 -- both MIT licensed).

```sh
cmake -B build -G "MinGW Makefiles"
cmake --build build
```

Drop the resulting `circle_lite.dll` + `mod.json` (flat, no subfolder) into:

```
<proton-pfx>/drive_c/users/steamuser/.prismloader/mods/
```

## Wiring it up to prism-tools

The `Player` tab's Save/Load buttons and the `Render` tab's hitbox toggle
are stubbed with `// TODO` comments pointing at the equivalent functions in
the `prism-tools` mod. Once you've resolved the `PlayerObject` offset and
hitbox draw function there, either:

- link `circle-lite` against `prism-tools`'s save/load functions directly, or
- have both mods communicate via `Prism::Event` (see `Event.hpp` in the SDK)
  so they stay decoupled.

## Next steps

- Add more tabs/categories as you build out QoL features.
- Swap the Insert-key polling for a proper keybind config screen (a text
  field + `GetAsyncKeyState` lookup table is enough for a first pass).
- Persist window position/size, not just the toggle states.

# Circle Lite

Full-featured mod menu for Geometry Dash via PrismLoader. 6-column Mega Hack-inspired layout with purple accent theme.

## Features

- **Player**: Noclip, God Mode, Practice Fix, Safe Mode, Unlock Icons (permanent)
- **Bypass**: FPS Bypass, TPS Bypass, Speedhack, Copy/Paste Hack, No Transition/Respawn
- **Creator**: Show Triggers, Show Routes, Verify Hack
- **Display**: Hitboxes, FPS Overlay, Show Pulse, HUD Toggle, Layout Mode
- **Bot**: Frame-perfect macro recorder/replayer with 5 slots, save/load macros
- **Config**: Save/Load settings, Checkpoint slots, Hotkey reference

Press **Tab** in-game to toggle the menu.

## Building

Requires CMake 3.20+ and MinGW (for Windows DLL).

```bash
cmake -B build -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-x86_64.cmake
cmake --build build
```

## Dependencies

- [Dear ImGui](https://github.com/ocornut/imgui) v1.90.9 (MIT)
- [MinHook](https://github.com/TsudaKageyu/minhook) v1.3.3 (MIT)
- [PrismLoader](https://github.com/DontletmeuseOPENCODE/PrismLoader) SDK

## Configuration

Settings are saved to `circle_lite.ini` next to the DLL.

### GD Version Notes

GD offsets are for version 2.206 x64. If your GD version differs:
- Update offsets in `src/Noclip.cpp` (`kDestroyPlayerOffset`)
- Update offsets in `src/UnlockIcons.cpp` (`kSharedStateOffset` etc.)
- To find offsets: pattern scan or check the GD modding community

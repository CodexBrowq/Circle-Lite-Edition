# Contributing to Circle Lite

## Scope

Circle Lite is a QoL/practice mod-menu shell. In scope:

- Practice tools (checkpoints, restart helpers, attempt tracking)
- Visual aids (hitboxes, FPS/frame info, HUD overlays)
- Editor tooling and cosmetic customization
- Menu/UI framework improvements (tabs, keybinds, config persistence)

## Out of scope

Features that bypass or fake gameplay outcomes are not accepted here,
regardless of how they're framed (a toggle, a "safe mode," an assist
option, etc.). This includes but isn't limited to:

- Damage/collision bypass (godmode, "force ignore damage," invincibility)
- Noclip
- Speedhack
- Click-between-frames
- Macro/clickbots that auto-complete levels

The reasoning is the same for all of these: they let someone submit a
"completion" of a level they didn't actually survive/play normally, which
is why the GD community treats hacked runs as bannable and strips them
from leaderboards. That holds no matter which loader or menu framework
it's attached to.

If you're not sure whether something falls in or out of scope, open an
issue describing the actual problem you're trying to solve (e.g. "I want
to practice X without losing all my progress") rather than the specific
mechanism -- there's often an in-scope way to solve it.

Issues requesting out-of-scope features will be closed, not left open.

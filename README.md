# DS2 Durability Scale - Remove or Multiply Durability (SotFS DLL)

![DS2 Durability Scale](assets/cover.png)

## Description
DS2 Durability Scale stops your equipment from wearing out in Dark Souls II: Scholar of the First Sin, or slows the wear by any multiplier you choose. Set the number once in the ini and it applies automatically every time you launch. Weapons, armor and rings are covered. Only the loss is changed, so repairs and everything else work like the stock game. It runs inside your own game only, changes nothing on disk, and nobody else needs it installed.

## Installation instructions
1. Download `DS2-Durability-Scale-1.0.0.zip` from the Releases page, or take `DS2DurabilityScale.dll` and `DS2DurabilityScale.ini` from the `dist` folder.
2. Copy `DS2DurabilityScale.dll` and `DS2DurabilityScale.ini` into the game's `Game\dllMods` folder (the `Game` folder is next to `DarkSoulsII.exe`).
3. If you use DS2-FPS-Unlock, open its ini and set `DurabilityFix = false`. It hooks the same functions and the two will conflict.
4. Start the game OFFLINE and load your character.

To change the amount, edit `DS2DurabilityScale.ini` with the game closed.
To check it works, hit something, then open `DS2DurabilityScale.log` in `Game\dllMods`. You should see lines like `delta=-0.2 -> -0`.
To uninstall, delete `DS2DurabilityScale.dll` and `DS2DurabilityScale.ini` from `Game\dllMods`.

## Main features
- `Scale = 0` removes durability loss completely (default).
- `Scale = 0.5` gives 2x durability, `Scale = 0.01` gives 100x, `Scale = 2` gives half durability (wears twice as fast), `Scale = 1` is vanilla. Any number from 0 up works. It scales how much durability you lose, it does not set the durability number itself.
- Weapons, armor and rings can each be switched on or off in the ini.
- An optional log (`LogSamples` in the ini, set 0 to turn it off) records the first changes it makes so you can verify it works.
- Open source (MIT).

### Settings (`DS2DurabilityScale.ini`)
| Key | Meaning |
|---|---|
| `Scale` | Multiplier on durability **loss**. `0` = none, `0.5` = 2x durability, `0.01` = 100x, `1` = vanilla, `2` = half durability. |
| `Weapons` / `Armor` / `Rings` | `1` / `0` to include or exclude each. |
| `SignMode` | `0` = negative changes are loss (default, verified), `1` = positive, `2` = both. |
| `LogSamples` | Log the first N changes to `DS2DurabilityScale.log`. `0` = off. |

## Requirements
- Steam version of Dark Souls II: Scholar of the First Sin, version 1.03 (64-bit). On any other build the mod may do nothing.
- [LazyLoader by ChurchGuard](https://www.nexusmods.com/darksouls3/mods/677) or another DLL loader that loads files from `Game\dllMods`.
- Optional: DS2-FPS-Unlock by zofrea1, with `DurabilityFix` turned off.

## Shout outs
Thanks to zofrea1, whose MIT-licensed [DS2-FPS-Unlock-Vanilla-Scholar](https://github.com/zofrea1/DS2-FPS-Unlock-Vanilla-Scholar) supplied the durability function signatures and the hook approach this mod is built on. Thanks to ChurchGuard for LazyLoader, which makes DLL mods like this one easy to install.

## How it works
At startup a background thread scans the game's code for four exact byte signatures (weapon, armor, ring and ring-on-hit durability functions), then installs a 5-byte inline hook on each. The hook multiplies the incoming durability change by `Scale` when it is a loss, then calls the original function. Nothing on disk is modified.

## Known limits
- Weapon hits are confirmed in play. The armor and ring hooks install but have not been confirmed in play yet (they should work).
- Rings that drain on a timer are not covered.
- Not for the original (non-Scholar) DS2.
- Offline use only. Using mods on FromSoftware's official servers is at your own risk. Tested working in SeamlessCoop.

## Build
Needs Visual Studio 2022 with the C++ x64 tools: run `build.bat`. It produces `DS2DurabilityScale.dll`.

## AI disclosure
**Code (AI-Generated):** The mod's C++ source was written almost entirely by AI, with Anthropic's Claude (Claude Code). That covers the DLL, the ini handling, the log output and the build script. The durability function signatures and the hooking approach come from zofrea1's human-written, MIT-licensed DS2-FPS-Unlock-Vanilla-Scholar; the AI read that code to learn the approach and wrote a separate DLL. The AI also built the project and packaged the release.

**Human role:** I (the author) decided what the mod should do, chose the options it offers (remove durability loss, or scale it by any multiplier), ran the build in the game myself, including with Seamless Co-op, checked that durability stayed put, and approved the final release. The source is public so anyone can review it.

**Media (AI-Generated):** The text on the Nexus page, this README and the release notes was drafted by Claude. The mod includes no AI-generated art, textures, audio, voices or other assets.

## License
MIT. See `LICENSE`. Not affiliated with FromSoftware or Bandai Namco. Back up your saves.

# DS2 Durability Scale - Remove or Multiply Durability (SotFS DLL)

![DS2 Durability Scale](assets/cover.png)

## Description
DS2 Durability Scale stops your equipment from wearing out in Dark Souls II: Scholar of the First Sin, or slows the wear by any multiplier you choose. Set the number once in the ini and it applies automatically every time you launch. Weapons, armor and rings are covered. Only the loss is changed, so repairs and everything else work like the stock game. It runs inside your own game only, changes nothing on disk, and nobody else needs it installed.

## Installation instructions
0. You need a DLL loader that loads files from `Game\dllMods`. [LazyLoader by Church Guard](https://www.nexusmods.com/darksouls3/mods/677) works: copy its `dinput8.dll`, `lazyLoad.ini` and a `dllMods` folder into the game's `Game` folder (next to `DarkSoulsII.exe`). Skip this if you already have one set up.
1. Download the version you want from the Releases page (`...-No-Durability-Loss.zip`, `...-2x-Durability.zip` or `...-10x-Durability.zip`, each is the complete mod), or take `DS2DurabilityScale.dll` and `DS2DurabilityScale.ini` from the `dist` folder.
2. Copy `DS2DurabilityScale.dll` and `DS2DurabilityScale.ini` into the game's `Game\dllMods` folder (the `Game` folder is next to `DarkSoulsII.exe`).
3. Start the game OFFLINE and load your character.

To change the amount, edit `DS2DurabilityScale.ini` with the game closed, or download a different version. Restart the game after changing it.
To check it works, hit something, then open `DS2DurabilityScale.log` in `Game\dllMods`. You should see lines like `delta=-0.2 -> -0`.
To uninstall, delete `DS2DurabilityScale.dll` and `DS2DurabilityScale.ini` from `Game\dllMods`.

## Main features
- `Scale = 0` removes durability loss completely (default).
- `Scale = 0.5` gives 2x durability, `Scale = 0.01` gives 100x, `Scale = 2` gives half durability (wears twice as fast), `Scale = 1` is vanilla. Any number from 0 up works. It scales how much durability you lose, it does not set the durability number itself.
- Weapons, armor and rings can each get their own multiplier (`WeaponScale`, `ArmorScale`, `RingScale`). Leave a line blank and it uses the global `Scale`.
- Three ready-to-use downloads: No Durability Loss, 2x Durability and 10x Durability. Each is the complete mod, so you only need one.
- If no ini is found next to the DLL, it creates a default one (no durability loss) that you can edit later. An existing ini is never overwritten.
- An optional log (`LogSamples` in the ini, set 0 to turn it off) records the first changes it makes so you can verify it works.
- Open source (MIT).

### Settings (`DS2DurabilityScale.ini`)
| Key | Meaning |
|---|---|
| `Scale` | Global multiplier on durability **loss**, used for weapons, armor and rings. `0` = none, `0.5` = 2x durability, `0.1` = 10x, `0.01` = 100x, `1` = vanilla, `2` = half durability. |
| `WeaponScale` / `ArmorScale` / `RingScale` | Optional. Type a number to give that kind its own multiplier. Blank (default) = use the global `Scale`. A kind set to exactly `1` is left completely alone. |
| `SignMode` | `0` = negative changes are loss (default, verified), `1` = positive, `2` = both. |
| `LogSamples` | Log the first N changes to `DS2DurabilityScale.log`. `0` = off. |

## Requirements
- Dark Souls II: Scholar of the First Sin (64-bit). The mod finds the durability functions by scanning the game's code, not by fixed addresses or a hash of the exe, and it ignores the bytes that shift between builds (jump distances and the offset to a global). It should therefore work on other builds of the game. It has only been tested in play on the Steam version 1.03 build (exe timestamp 1663233821). If a build's code for these functions is different, the mod does nothing and `DS2DurabilityScale.log` says which function was not found.
- [LazyLoader by ChurchGuard](https://www.nexusmods.com/darksouls3/mods/677) or another DLL loader that loads files from `Game\dllMods`.

## Compatibility
- **DS2-FPS-Unlock by zofrea1:** works with it, with `DurabilityFix` on or off. Both mods change the same durability functions. If FPS-unlock's `DurabilityFix` is on, this mod chains in front of it, so both apply: the loss is scaled by this mod first, then by FPS-unlock's frame-rate correction. The log (`DS2DurabilityScale.log`) then says "chained in front of another mod's hook". Tested in play with `Scale = 0.5` and `DurabilityFix = true`.
- **If the log says CONFLICT:** the mod could not chain onto the other mod's hook. If you're using DS2-FPS-Unlock by zofrea1 you must then turn off its `DurabilityFix` (set `DurabilityFix = false` in every `DS2-FPS-Unlock*.ini` in the Game folder) and restart the game.
- **Other mods that change durability:** handled the same way when they patch the game before this mod starts. A mod that patches after this one, or one that keeps rewriting its own patch, can break either mod. Turn one of them off.

## Shout outs
Thanks to zofrea1, whose MIT-licensed [DS2-FPS-Unlock-Vanilla-Scholar](https://github.com/zofrea1/DS2-FPS-Unlock-Vanilla-Scholar) supplied the durability function signatures and the hook approach this mod is built on. Thanks to ChurchGuard for LazyLoader, which makes DLL mods like this one easy to install.

## How it works
At startup a background thread scans the game's code for four byte patterns (weapon, armor, ring and ring-on-hit durability functions), then installs a 5-byte inline hook on each. The patterns skip the few bytes that differ between builds, such as jump distances and the offset to a global, and if a pattern matches more than once the match next to the other three functions is used. If a function can't be found, the log says so and names the closest near-match. The hook multiplies the incoming durability change by that kind's scale (its own value, or the global `Scale` if blank) when it is a loss, then calls the original function. Nothing on disk is modified.

## Known limits
- Weapon hits, armor hits and ring on-hit changes are confirmed in play, each with its own scale. The plain ring hook installs but has not been seen firing (rings that drain on a timer may not go through it).
- Rings that drain on a timer are not covered.
- Settings are read when the game starts, so changes need a restart.
- Not for the original (non-Scholar) DS2.
- Offline use only. Using mods on FromSoftware's official servers is at your own risk. Tested working in SeamlessCoop.

## Changelog
**1.1.3**
- Better chance of working on other builds of the game. The durability functions are found by code pattern that ignores the bytes that shift between builds (jump distances and the offset to a global), a look-alike match is settled by taking the one next to the others, and the log now shows the exe build and the closest near-match if a function can't be found. Tested in play on Steam 1.03 only.

**1.1.2**
- Works together with DS2-FPS-Unlock's DurabilityFix. If another mod has already hooked the durability functions, this mod now chains in front of it instead of failing, so both apply. The log says so with a clear note.

**1.1.1**
- If no ini is found next to the DLL, it creates a default one (no durability loss) that you can edit later. An existing ini is never overwritten.

**1.1.0**
- Weapons, armor and rings can each have their own multiplier (`WeaponScale`, `ArmorScale`, `RingScale`). A blank line uses the global `Scale`.
- Much clearer ini, and three ready-to-use downloads: No Durability Loss, 2x Durability and 10x Durability.
- Existing 1.0.0 inis still work.

**1.0.0**
- First release. Removes durability loss, or scales it by one multiplier, for weapons, armor and rings.

## Build
Needs Visual Studio 2022 with the C++ x64 tools: run `build.bat`. It produces `DS2DurabilityScale.dll`.

## AI disclosure
**Code (AI-Generated):** The mod's C++ source was written almost entirely by AI, with Anthropic's Claude (Claude Code). That covers the DLL, the ini handling, the log output and the build script. The durability function signatures and the hooking approach come from zofrea1's human-written, MIT-licensed DS2-FPS-Unlock-Vanilla-Scholar; the AI read that code to learn the approach and wrote a separate DLL. The AI also built the project and packaged the release.

**Human role:** I (the author) decided what the mod should do, chose the options it offers (remove durability loss, or scale it by any multiplier), ran the build in the game myself, including with Seamless Co-op, checked that durability stayed put, and approved the final release. The source is public so anyone can review it.

**Media (AI-Generated):** The text on the Nexus page, this README and the release notes was drafted by Claude. The mod itself includes no AI-generated art, textures, audio, voices or other assets. The cover image's layout and text were made with AI help; the Old Knight's Hammer in it is a render from the game.

## License
MIT. See `LICENSE`. Not affiliated with FromSoftware or Bandai Namco. Back up your saves.

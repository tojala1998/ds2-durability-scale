# DS2 Durability Scale

A small DLL mod for **Dark Souls II: Scholar of the First Sin (64-bit, Steam)** that scales or removes
equipment durability loss. Single-player / client-side: it only changes your own game process.

## Install
1. Use a DLL loader that loads files from a `dllMods` folder (the one beside `DarkSoulsII.exe`).
2. Copy `dist/DS2DurabilityScale.dll` and `dist/DS2DurabilityScale.ini` into `dllMods`.
3. If you use zofrea1's DS2-FPS-Unlock, set `DurabilityFix = false` in its ini. It hooks the same functions.
4. Launch the game.

## Settings (`DS2DurabilityScale.ini`)
| Key | Meaning |
|---|---|
| `Scale` | Multiplier on durability **loss**. `0` = none, `0.01` = 100x durability, `1` = vanilla. |
| `Weapons` / `Armor` / `Rings` | `1`/`0` to include or exclude each. |
| `SignMode` | `0` = negative changes are loss (default, verified), `1` = positive, `2` = both. |
| `LogSamples` | Log the first N changes to `DS2DurabilityScale.log`. `0` = off. |

## How it works
At startup a background thread scans the game's code for four exact byte signatures (weapon, armor, ring,
and ring-on-hit durability functions), then installs a 5-byte inline hook on each. The hook multiplies
the incoming durability delta by `Scale` when it is a loss, then calls the original function.
Nothing on disk is modified. Rings that drain on a timer are not covered.

Tested on the Steam build with `DarkSoulsII.exe` file version 1.0.3.0: all four signatures match once, and
weapon hits logged `delta=-0.2 -> -0` with durability staying put.

## Build
Needs Visual Studio 2022 with the C++ x64 tools: run `build.bat`. It produces `DS2DurabilityScale.dll`.

## Credits and license
MIT. Byte signatures and the inline-hook approach come from
[DS2-FPS-Unlock-Vanilla-Scholar](https://github.com/zofrea1/DS2-FPS-Unlock-Vanilla-Scholar) by zofrea1 (MIT).
Not affiliated with FromSoftware or Bandai Namco. Use offline or in private co-op at your own risk; back up your saves.

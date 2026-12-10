// Generated from dist\DS2DurabilityScale.ini. Written next to the DLL when no ini exists.
#pragma once
static const char kDefaultIni[] = R"INI(
; ============================================================================
;  DS2 Durability Scale - settings
;  Default: No Durability Loss. Weapons, armor and rings never lose durability.
;  (This file was created automatically because no ini was found next to the DLL.)
;
;  Edit this file with the game CLOSED. Changes apply the next time you launch.
; ============================================================================
;
;  The numbers below are multipliers on how much durability you LOSE:
;
;      0      never loses durability (no loss)
;      0.5    loses it half as fast    (2x durability)
;      0.1    loses it 1/10th as fast  (10x durability)
;      0.01   loses it 1/100th as fast (100x durability)
;      1      normal game wear         (nothing changes)
;      2      loses it twice as fast   (half durability)
;
;  Any number from 0 up works. This changes how much you lose on each hit.
;  It does not set the durability number itself.
;
; ----------------------------------------------------------------------------
;  GLOBAL SETTING: applies to weapons, armor and rings together.
; ----------------------------------------------------------------------------

[Durability]
Scale = 0

; ----------------------------------------------------------------------------
;  OPTIONAL: set one kind on its own.
;  Leave a line BLANK to use the global Scale above.
;  To give weapons, armor or rings their own value, type a number after the
;  equals sign. Example:  ArmorScale = 0.5   (armor lasts twice as long, while
;  weapons and rings still use the global Scale).
; ----------------------------------------------------------------------------
WeaponScale = 
ArmorScale = 
RingScale = 

; ---- Advanced: you normally do not need to touch these ----
; SignMode: 0 = only reductions count as loss (correct for this game). Leave at 0.
SignMode = 0
; LogSamples: write the first N changes to DS2DurabilityScale.log so you can
; check it is working. 0 = off.
LogSamples = 40)INI";

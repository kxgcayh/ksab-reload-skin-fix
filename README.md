# KSAB Reload Skin Fix

**Version 1.0.0**

Fixes the invisible body after loading a save with Kagura Style Armor Break (KSAB): the neck, chest, arms or legs of
a worn outfit are gone and the hands float. SKSE plugin, no plugin file, nothing for LOOT to sort.

## Requirements

- [SKSE64](https://skse.silverlock.org/)
- [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)
- [Kagura Style Armor Break](https://www.nexusmods.com/skyrimspecialedition/mods/200454) 1.2.0. Without `KSAB.esp`
  loaded the plugin does nothing.

## Target versions

Skyrim Special Edition and Anniversary Edition (CommonLibSSE-NG, built and tested on 1.7.104 with SKSE 2.3.1).
Not built for Skyrim VR.

## The problem

While an actor is damaged, KSAB puts its own under-body armour on them and hides the skin shapes the outfit carries
(neck, arms, legs), so they do not flicker on top of the under-body. KSAB shows those shapes again only when it takes
the under-body off.

Before a save loads, KSAB forgets the under-body without showing that skin. When the save you load has the same outfit
on but no under-body (for example a save from before the fight, or after a death), the game keeps the outfit's 3D,
hidden skin included, and nothing shows it again. Re-equipping the outfit fixes it, until the next time.

## What the plugin does

After each successful load it checks the player and every actor in high process three times (2, 5 and 9 seconds
after the load, after KSAB's own after-load checks). Loading again before the third check cancels the checks
left from the earlier load. For an actor that wears nothing from `KSAB.esp`, it shows the
outfit skin shapes (FaceGen-tint geometry) that are hidden. It does not touch:

- actors wearing a KSAB item (the under-body or its variants): KSAB hides their skin on purpose;
- a whole armour piece KSAB hid (a torn-off item): KSAB's own after-load pass handles those;
- anything when `KSAB.esp` is not loaded.

Nothing is unequipped, so KSAB's durability, enchantments and other mods' equip scripts are not affected. Each pass
is logged to `Documents/My Games/Skyrim Special Edition/SKSE/KSABReloadSkinFix.log`.

## Install

Install with a mod manager. Load order does not matter.

## Build from source

See [BUILDING.md](BUILDING.md).

## Verification status

- The bug was reproduced in game on 2026-11-27 (save at full health, damage the player so KSAB puts the under-body
  on, load that save): neck, chest and arms invisible; `QueueNiNodeUpdate` did not fix it, re-equipping did.
- The plugin (1.0.0), tested in game on Skyrim AE 1.7.104 on 2026-11-27:
  - the player, after the load above: the hidden skin is shown on the first check;
  - a female NPC (KSAB `bEnableFemaleNPC=1`) in the same case: her hidden skin is shown;
  - a save made while the under-body is worn: KSAB restores it and the plugin leaves the actor alone;
  - two loads in quick succession: the checks left from the first load do not run.
- Not tested: Skyrim SE 1.5.97. Details: NOTES.md.

## Credits and permissions

- [Kagura Style Armor Break](https://www.nexusmods.com/skyrimspecialedition/mods/200454) by miyata0105: GPL-3.0-or-later,
  modification allowed under the GPL per the Nexus page. The skin-showing logic follows KSAB 1.2.0's
  `ShowOutfitSkinFragments`. No KSAB file is included.
- [CommonLibSSE-NG](https://github.com/alandtse/CommonLibSSE-NG) contributors, [{fmt}](https://github.com/fmtlib/fmt) and
  [spdlog](https://github.com/gabime/spdlog), statically linked; notices in `THIRD-PARTY.txt`, shipped as
  `SKSE/Plugins/KSABReloadSkinFix-THIRD-PARTY.txt`.

## License

GPL-3.0-or-later (see LICENSE, shipped as `SKSE/Plugins/KSABReloadSkinFix-LICENSE.txt`), because the plugin follows KSAB's GPL code.

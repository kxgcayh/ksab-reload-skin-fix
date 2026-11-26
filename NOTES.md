# Notes

## Build
1.0.0 build SHA-256: `79064806b6ccf3d9b48744395f2cd31047405e4a0bad168d12b5e10bd08f5c39` (clang-cl cross build, CommonLibSSE-NG install v15.5.0-116-g47fdd2718).

## Bug reproduction (2026-11-27, DevBench, AE 1.7.104)
Save KSABRepro_Base at full health (Roughspun Tunic 03C9FE, Footwraps 03CA00); `DamageActorValue Health 55`: KSAB.log
`under-body on for 00000014`, `hid outfit skin fragment CBBE`, `Feet`; console `load KSABRepro_Base`: no `showed ... again`
in KSAB.log, neck/chest/arms invisible. `QueueNiNodeUpdate` on the player: no change. Unequip + EquipItem of both pieces: fixed.

## In-game test of this build
Passed 2026-11-27 03:14 (DevBench, Skyrim 1.7.104, build sha256 79064806...): load KSABRepro_Base; DamageActorValue Health 55 on 0x14 (KSAB.log: under-body on, hid 'CBBE' and 'Feet'); load KSABRepro_Base. Plugin log pass 1: "showed outfit skin 'CBBE' of 0003C9FE", "'Feet' of 0003CA00", 2 shapes shown; passes 2-3: 0. Screenshot shot_1795724072723_0.png: neck, arms, feet visible. Not exercised: loading a save that has the under-body worn (the leave-alone path), and NPCs.

Release review 2026-11-27 (fixes approved by the author): load counter so passes queued for an earlier load are skipped (kPreLoadGame/kNewGame/kPostLoadGame bump it); LICENSE shipped as SKSE/Plugins/KSABReloadSkinFix-LICENSE.txt; THIRD-PARTY.txt added (CommonLibSSE-NG GPL-3.0-or-later + MIT/hde64 parts, fmt 12.2.0, spdlog 1.17.0). New build sha256 ac0188d3b375be23...: the 03:14 pass above was on 79064806..., so the in-game test must be re-run on this build, plus a quick double reload.

Re-test of build ac0188d3... 2026-11-27 03:26-03:27 (DevBench): same repro, pass 1 showed 'CBBE' (0003C9FE) and 'Feet' (0003CA00). Double reload (second load right after pass 1 of the first): log shows 1 pass from the first load, then 3 new passes 3.9/3.0/4.0 s apart; the first load's passes 2 and 3 did not run.

Extra tests 2026-11-27 03:30-03:34 (build ac0188d3..., DevBench): (a) save made while the under-body is worn (KSABRepro_UnderBody): on load KSAB restores the under-body; plugin passes 1-3 '1 wearing a KSAB item (left alone)', 0 shown; screenshot shot_1795725170668_0.png shows KSAB's torn look intact. (b) NPC: Elenwen 0x13269 placed (ref FF00212A), save KSABRepro_NPCBase, DamageActorValue Health 160/282 (KSAB: under-body on, hid 'CBBE'), load: pass 1 "FF00212A: showed outfit skin 'CBBE' of 00065BBF"; screenshot shot_1795725286601_1.png. Still untested: Skyrim SE 1.5.97 (no SE install here).

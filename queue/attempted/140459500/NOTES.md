
## 2r-n6k7 (claude), 2026-12-16 12:20:12

# 0x0000000140459500 — LTCG dropped 5th argument on callee 0x1403AD3B0

- Function identity: `SKILLS_AuraCallback_ApplyAreaDamage` / `ApplyCopiedDamage` (cf. Iblis-Codex `Skills.cpp:860`, `SkillAss.cpp:1565`) with a `if (!pUnit) return 0;` guard.
- `0x00000001403991D0`: `D2DamageStrc` copy constructor (`0x180` bytes: `+0x40` `blz::small_vector` with `0x100`-byte inline buffer, `+0x158` `Tagged14005F1C0` callback).
- `0x00000001403AD3B0`: `SKILLS_ApplyDamageToTarget(pGame, pOwner, pUnit, &tDamage, 0)`.
- **Blocker (LTCG dropped arg 4 / 5th param `[rsp+0x20]`):**
  - All 4 call sites of `0x00000001403AD3B0` (`0x1403ad540`, `0x1403b8460`, `0x140449520`, `0x140459500`) set args 0..3 and never write `[rsp+0x20]` (`set_counts = [4, 4, 4, 4, 0, 0]`), because LTCG dropped the unused 5th argument while keeping the `0x1c0` frame (`tLocal` at `[rsp+0x30]`, cookie at `[rsp+0x1b0]`).
  - With the 4-arg declaration, every instruction matches identically except the frame is `0x1b0` (`tLocal` at `[rsp+0x20]`, 198 B vs 201 B because `cmp [rsp+0x70], 0` uses disp8 instead of disp32 for `0x80`).
  - With the real 5-arg declaration (`..., int bUnused` passing `0`), every instruction, register, and stack offset (`0x1c0`, `0x1b0`, `0x30`, `0x188`, `0x80`, `0x70`, `0x1e0`) is 100% identical to the image (212 B vs 201 B: only the 8-byte `mov dword ptr [rsp+0x20], 0` at `+0x4e` plus the resulting 3-byte `jmp rel32` vs `rel8` at `+0x2c`).
  - Needs `"0x00000001403AD3B0"` with `"dropped": [4]` in `build/ltcg_dropped_args.json` (owner approval), after which this candidate goes immediately EQUAL.

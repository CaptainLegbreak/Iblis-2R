
## 2r-c2b4 (claude-cloud-c2), 2026-12-15 08:40:28

StartModeID (D2R). Full body reconstructed in best.cpp/candidate.cpp from the disassembly (signature
pGame, pUnit, pSkill, nMode, nUnitType, nTargetGUID, nArg7, nArg8; the skill lookup 0x14006CD90 and the
target resolver 0x14033E200 are D2R additions; mode chart g_14164C2C8 stride 0x18).

Blocker: 0x14033E200 never reads its 6th argument and LTCG dropped its setup (no store to [rsp+0x28] in the
original), but 0x14033E200 has fewer than 20 call sites so it is not in build/ltcg_dropped_args.json and the
matcher cannot strip our store. Any source passes something there: a constant 0 grabs a zero register early
(r14) and shifts the allocation; an uninitialised int adds a 4-byte frame slot (0x48 -> 0x58). Once the owner
adds 0x14033E200 arg 5, retry with the constant form.

Other differences left (diff-able by hand):
- skill flags: the original does movzx ecx,[txt+0x24]; and ecx,0x10; setne r15b and later test ecx,ecx; every
  bool form tried (!= 0, ternary, BYTE, helper returning != 0, byte bit-set helper) gives shr/and. Byte 0x28's
  0x80 test only comes out as `test byte` when the field is a dword (a byte field gives cmp/jge).
- pSkill/nMode: keep a register copy (pUseSkill = pSkill after the resolver call), as candidate.cpp does; that
  matches the original's rsi/r12 reload from the param homes.

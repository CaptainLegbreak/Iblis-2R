
## 2r-l37k (claude), 2026-12-24 03:03:30Z

# 0x1403D4B30 (2r-l37k) — the minion half of MONSTERUNIQUE_SpawnMinions; two dropped arguments in the way

best.cpp follows D2MOO's MONSTERUNIQUE_SpawnMinions (MonsterUnique.cpp) after its bSpawnMinions test: minion id from
monstats +0x5A, count from SEED_RollRangedRandomNumber on unit+0x28 (stack args 5 and 6), spawn through 0x140430750
(with a coord list) or 0x140430680, then 0x1403D4310 (umod transfer), AIGENERAL_SetOwnerData, AllocMinionList,
SetOwnerGUIDAndType and the type flag 0x10, with the spawn flags `nFlags |= 0x240` each time round. Every block is there.

What is left is two dropped arguments and the registers they move:
- 0x140430750's 5th argument (in build/ltcg_dropped_args.json): the original has no store at [rsp+0x20]. match.py's
  stackargs pass refuses ("no single store of argument 6"): compiled without that parameter, both spawn calls have the
  3 and the flags in the same slots, so the compiler hoists those stores above the branch.
- 0x1403D4310's 3rd argument (r8 is never set before the call; not in the table yet). Its body (queue/attempted/1403D4310)
  never reads it.
With both setups in our compile, nMinionId lands in r14 instead of ebp and the flags in si instead of r14 (and 0xFFFC
in ebp instead of esi). Next step: an entry for 0x1403D4310 argument 2 in the table, then a look at whether the
stackargs pass can take stores hoisted above a branch.

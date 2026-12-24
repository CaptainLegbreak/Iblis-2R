
## 2r-mkh0 (esk), 2026-12-19 00:17:12

Positively identified MONSTERMODE_StartDead primary MonsterMode.cpp1641, validated core table mode12. Actual modern Game,Unit,direction CleanupDeath opaque ABI inferred from complete identified caller; no body inspection or clobber assumptions. Timer deletion is actual Event.cpp280 traversal, type8 and9, saved next38, actual matched335020 free-timer declaration retains canonical typed node.

Two stock probes. Faithful combined nullable-unit+mode source195/native190. Explicit semantic null arm (CombatMode12, return1; the two Delete traversals are empty) gives190B but pointer/argument setup phase differs: ours XOR EDX vsnative MOV RDX,RSI null carrier, game RCX reload deferred to Combat call rather than directly after CleanupDeath; loop NOP encoding consequently differs. No exact claim. source195.cpp retains initial source; candidate is190 semantic null-arm form. No padding/flags/fake uses added.

Official pinned image/stocktools, no legacy wrapper.

## 2r-l37k (claude), 2026-12-24 03:10:32Z

## 2r-mkh0 (esk), 2026-12-19 00:17:12

Positively identified MONSTERMODE_StartDead primary MonsterMode.cpp1641, validated core table mode12. Actual modern Game,Unit,direction CleanupDeath opaque ABI inferred from complete identified caller; no body inspection or clobber assumptions. Timer deletion is actual Event.cpp280 traversal, type8 and9, saved next38, actual matched335020 free-timer declaration retains canonical typed node.

Two stock probes. Faithful combined nullable-unit+mode source195/native190. Explicit semantic null arm (CombatMode12, return1; the two Delete traversals are empty) gives190B but pointer/argument setup phase differs: ours XOR EDX vsnative MOV RDX,RSI null carrier, game RCX reload deferred to Combat call rather than directly after CleanupDeath; loop NOP encoding consequently differs. No exact claim. source195.cpp retains initial source; candidate is190 semantic null-arm form. No padding/flags/fake uses added.

Official pinned image/stocktools, no legacy wrapper.

## 2r-l37k (claude), 2026-12-24

Down to one moved instruction (16 bytes). best.cpp writes the null arm as `if (!change->unit) { f(game, unit, 12);
return 1; }` with the call taking the local `unit`: testing the field again (not the local) keeps the original's
`mov rdx,rsi` (the null unit passed through its register, while the late peephole still makes `lea r8d,[rsi+0Ch]`).
Left: the original reloads rcx (`mov rcx,rdi`) right after the CleanupDeath call (0x140387EA0), since rcx still holds
the game on the path that skips it; ours puts the reload at the join, before 0x14032D230. Tried: the call in both
arms, `!= 0`, the direction read first, CleanupDeath as a forceinline with the mode test inside, automut and a
300-chain WALK.

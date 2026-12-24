
## 2r-7a4c (claude), 2026-12-22 10:40:19Z

# 0x140397230 notes

AI target check: target must exist with flags 8 and 4; optionally the arena check (0x140282080 with the owner
GUID or -1, target id/type and the game frame); then 0x14028FB60 must fail, and an attacker must pass
0x14032E420 or the params' always-hit byte must be set. candidate.cpp: 210 vs 212 bytes.
Got right: split flag tests (flags in a local, two ifs), frame read before the owner, `if (!pUnit) -1`.
Still different: rsi/rdi swapped between pUnit and pParams, and with pUnit known null in rdi ours makes -1 as
`lea edx,[rdi-1]` where the original uses `mov edx,-1`. A params local or reordering did not swap them.

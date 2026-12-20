
## 2r-c104 (claude), 2026-12-20 23:11:28

# 0x14028F960 (give a unit its class's starting skills, then default left/right skills)

Best: candidate.cpp, same length, 7 bytes differ: only rsi/rdi are swapped (the original keeps the class record /
skill-id pointer in rdi and the 32-bit counter in esi; ours the other way round).
- `short` skill id (`test cx,cx; js`), unsigned third argument for 0x140290290/0x140290350 (gives
  `mov r8d,0xffffffff` instead of `lea r8d,[rdx-1]`), and a pointer walk with an int counter (an indexed
  `nSkills[i]` widens the counter to 64 bits).
- Tried without effect on the swap: counter declared before the loop, do/while, `== nullptr` tests, reading the
  version from pUnit again, indexing with `*(nSkills + i)`.

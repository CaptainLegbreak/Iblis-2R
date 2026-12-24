
## 2r-pty9 (claude), 2026-12-21 22:48:33Z

# 0x1400D5890 notes (chat 2r-pty9)

Target check for a unit's current skill at a float position: looks up the unit by id, its registry record (flags at +0x32);
bit 1 checks the skill's target mode (+0x231 → collision masks 4, 0x1C09, 0x180, 0x804, 0x805 through 14024D8F0);
bit 2 needs a room at the position and, unless skill +0x25 bit 0 is set, refuses levels 1, 40, 75, 103 and 109 (towns).
candidate.cpp (v5) has the right instructions and block order, 484 vs 485 bytes. Left over:
- register allocation: retail keeps the unit in rbp, the result in sil, the flags in edi and the registry in rbx;
  ours uses rsi, bpl, ebx and rdi;
- retail scales the slot with imul rdx and reads [rdx+rbx+0xd4c]; ours imul rax;
- in the bit-2 part retail duplicates `and al, sil` into each return of the room check; ours merges it.
Tried: unsigned id and slot (needed), single-exit structure (needed), `&` instead of `&&` (needed), entry pointer local,
!pUnit ?: order, putting the slot call inside the argument (worse).

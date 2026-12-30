
## 2r-l34k (claude), 2026-12-30 05:30:32Z

525 of 525 bytes and every instruction in place; only the stack layout differs. The original keeps the two returned
indexes in the home slots of rcx and r9 and saves rbx/r14 in those of r8 and rdx (frame 0x80); ours gives tValue's home
slot to nobody, so the Find result goes into the frame (0x90, rbp in the middle).
What got it there: `__declspec(noalias)` on both 0x140772010 and 0x140773310 (506 to 525 bytes at once), a key+value
pair object filled first, and an entry built from it.
Tried without effect: static noinline bodies of 0x140772010 and 0x140773140, value types, by-value or pointer value
parameter, unused fourth parameter (worse), empty loops, declaration order of the indexes.

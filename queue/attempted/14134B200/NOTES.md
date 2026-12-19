
## 2r-uct3 (claude), 2026-12-19 23:18:31

# 0x14134B200

Unless the pending block at +0x20 is empty or the worker's stopped flag (read under its SRW lock) is set, drains the
worker's lock-free queue at +0x30 with 0x141346940 and calls 0x141345930(worker, -1, context).

candidate.cpp matches every instruction (the `volatile int` count gives the original's `mov eax,[rax+8]; test; sete dl`)
except two layout details, 149 vs 158 bytes:
- the original pads the drain loop's head to 16 bytes with a 9-byte nop; ours has no loop alignment;
- the original restores rbx right after `test bl,bl`, before the branch; ours restores it in the shared exit.
Tried: `while`, `do/while`, `for(;;){if(!pop)break;}`, `if(!stopped){...}`, inline IsStopped/Clear helpers. None
changed either detail. Both look like the loop being weighted as hot, which no source shape here reproduced.

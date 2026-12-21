
## 2r-cl07 (claude), 2026-12-21 05:24:07Z

# 0x140EF7200 notes (2r-cl07)

One of four pool destructors (140EF64C0, 140EF65E0, 140EF7040, 140EF7200) built from the same template: a lock
at +0x08, a free count at +0x30, and a fixed item array. The destructor waits under the lock until every item is
back, backing off (pause, then a timed delay of count*80 ticks, then SwitchToThread, then Sleep(0)), then destroys
the items in reverse and the lock.

candidate.cpp has the right size and every instruction but the registers (30 bytes differ): the original keeps the
backoff counter in esi and the free count in edi; ours uses ebx/edi.

New for the timed delay (same loop as queue/attempted/1407F3760 and 14093E9A0): writing it as
`do { nElapsed = Elapsed(nStart); if (nElapsed < nDelay) _mm_pause(); } while (nElapsed < nDelay);` stops the
first-iteration peel and gives the original's unpeeled loop and size. Tried for the registers: the counter by value,
a for loop, the count read inline, a flipped compare, a bool flag, and a spin-wait class (closest: 30 bytes).

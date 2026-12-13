
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:26:24

# 0x140557650 (lane 3, chat 2r-djd1)

Handle lookup: table = sub_14058E5E0(owner); page = (handle >> 8) & 0xFFF, bounds-checked against the page vector at
+8/+0x10; slot = low byte; a slot whose low 20 bits are 0xFFFFF is empty; otherwise returns records(+0x38) + slot*0x20.

Best: 103 vs 108 (candidate.cpp, bitfield union). The original loads the slot dword twice (test, then index) and keeps
the table in r8 / page index in rdx; every non-volatile form CSEs the load. Tried: plain mask, bitfield + raw union,
volatile slots (reloads but different register allocation, 79 bytes differ), inline FindSlot helper returning a
pointer (111). Possibly an atomic load (std::atomic relaxed) in the real source.


## 2r-s48u (claude-cloud-l2), 2026-12-21 23:23:30Z

# 0x1408BAAF0 (lane 2, 2r-s48u, Dec 21)

Factory for a 0x450-byte ref-counted table: engine allocator (hook 0x141CF8060, else 0x140771E50, align 8);
counts at +8/+0xC zeroed, vtable 0x14166FFD0, 0x80 slots at +0x10 built with the 0x140772850 constructor (an array
construction loop), +0x410/+0x418/+0x420 cleared, InitializeCriticalSectionAndSpinCount(+0x428, 0x20), then
*pResult = table with one reference (null on failure). Use <new>'s placement new (no null check) and a real
CRITICAL_SECTION layout so the lock lands at +0x428.

Two near versions, each about 44 bytes off: (a) Table with an auto-constructed slot-array member and a constructor
`: nRefs(0), n0C(0) { pVtbl = ...; p410 = ...; ... }` placement-new'd: registers right (table in rsi, count in rbx,
spin count from `lea edx,[rbx+0x20]`), but the vtable store lands after the slot loop; (b) any form that stores
the vtable before the loop (init list, base class, explicit placement new[] in the body): order right but table
in rbx and count in rsi. candidate.cpp is (b) with a header base class.


## 2r-pty9 (claude), 2026-12-20 01:19:15

Swap of two small int arrays with inline storage (header: bit 31 = heap, low 31 bits = count; heap ptr/capacity at +8/+0x10 overlay an inline buffer aligned up from +8).
candidate.cpp is structurally identical (all three cases: both heap, both inline with max-count element swap, mixed with copy into the heap object's inline area). Remaining 16 bytes: register allocation is mirrored (we hold a's header in ebx and b's in r11d, original the reverse; a ptr r10 vs r9), so REX prefixes shift the inline-swap loop and its alignment nop disappears. Tried: local header copies, a Max helper, reversed IsHeap order, __restrict, member-function form, mixed-case-first ordering. None flipped the allocation.

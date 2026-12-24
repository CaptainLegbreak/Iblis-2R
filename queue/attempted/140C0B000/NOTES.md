
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 01:37:49Z

# 0x140C0B000 (lane 4, 2r-l4k9)

Long fill shape (acquire 0x140C0B2A0, four getter/fill pairs, 0x1406BB8C0 tick stamp), then under the lock an inlined ring commit (best.cpp, Owner_140C0B000::Commit).

Result: DIFF, ours 357 bytes, the original 356. Everything up to the commit matches. Three differences left, all in the grow path:
- The original reloads the count for the end pointer (`imul r8, [rdi+0x10], 0xb0`); ours keeps it in r8 from the modulo. The original keeps the modulo's divisor in rcx.
- The original saves rsi in the prologue and never uses it; ours saves it only around the grow path.
- Growth: the original branches (`test; jne; mov edx,1; jmp; add rdx,rdx; jne; mov edx,0xa`); ours uses cmove for the 10 fallback.
Tried: if/else growth, `nNew = 1; if (n) {...}`, `n*2` first, reading pSlots each time, a local size for the modulo. None changed the register choice. Probably the original commit is a template ring buffer method with more live values; worth trying it as a separate inlined class over SlotArray_140C0B230.

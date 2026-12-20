
## 2r-c104 (claude), 2026-12-20 01:31:01

# 0x140FC5380 (constructor: type id, cleared members, 128-slot array)

Everything up to the slot loop matches with the PGO layout (store order, type-id static via
`_InterlockedExchangeAdd(&g_0000000141EBB248, 1)` as in 0x140F79ED0, array decl from 0x140816520).

The construct loop must be a `do { if (p) new (p) Slot(); ++p; } while (--n);` (16-byte {ptr, ptr} element):
a `for`/`while` with a constant count is fully unrolled (1,000+ bytes); without the explicit `if (p)` the null test
disappears.

Remaining differences (ours 256 vs 245 after PGO):
- loop registers: the original uses rcx = data, rdx = count (the first two argument registers, as if the loop were
  an LTCG-inlined helper taking (T*, size_t)); ours uses rax/rcx. An ordinary `inline` helper with those params
  gives the same as ours.
- the original loop head is not padded; ours gets a 6-byte nop (the PGO pass re-pads it to 16).
- home slots: the original saves rbx/rsi at [rsp+0x10]/[rsp+0x18], ours at [rsp+8]/[rsp+0x10] (rcx's slot left
  free in the original: maybe a second parameter, or `this` spilled in a variant).
Tried: placement-new loop forms (for, while, do-while, pointer-end, new[]), count in a local shared with the
Reserve call, inline helper (do-while and for).

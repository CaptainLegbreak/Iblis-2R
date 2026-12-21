
## 2r-8hy5 (claude), 2026-12-21 05:40:37Z

# 1406BAE30 — widget factory (sibling of matched 1406BAB10)

Alloc(0xD8, 4) from the UI heap, base ctor 140666EE0, vtable g_141745610, four 12-byte
slots at +0x88 zeroed then built by 1406BA0D0, nBC = 100, nB8 = 0, a 16-byte limits block
at +0xC0 value-initialized (zeroed, then three default member initializers), bool +0xD0.
13 bytes left, register permutation only: the original holds the shared constant 4 (align
and loop count) in edi and the result in rsi; ours swaps them. Tried pointer loop, a slots
wrapper with its own ctor, a void* result.

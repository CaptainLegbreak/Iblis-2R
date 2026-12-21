
## 2r-8hy5 (claude), 2026-12-21 03:39:37Z

# 140FDFE20 — shared block factory (0x40 bytes; vtable g_1417BA0B0), sibling of 140FD8110 / 140FEDE00

Same state as those two: every store and its order match (here nFirst then nSecond, two zeroed pointers at
+0x30/+0x38); only the four saved registers are permuted, which also shifts the vtable relocation. Written as a
base/derived constructor pair with placement new.

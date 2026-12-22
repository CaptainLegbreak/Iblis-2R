
## 2r-cl07 (claude), 2026-12-22 05:01:51Z

# 0x140D81710 notes (2r-cl07)

Ported from the matched sibling 140D7F510 (same handle lookup: index, type, serial, list walk at +0x95A4, entries 0x2A0 at +0x250, count +0x248), then forwarding five values to 0x140D9B330.

Result: 239 bytes against 255. The logic and every branch line up. The gap is register choice only:
- The original copies the fourth argument (r9d) into edi up front and keeps the serial in r9d. Ours keeps the serial in edi and leaves r9 untouched.
- The original also pads the list loop with a 6-byte nop for alignment.

Tried with no change in size: signed or 64-bit fourth argument, a local copy of it, serial as `& 0xFFFF`, helper locals reordered, a 32-bit handle helper, a reference out-param, `__forceinline`. A `unsigned short` serial gives 241.

Next idea: the callee's real prototype (third argument type, or a struct passed by value) may change the allocation.

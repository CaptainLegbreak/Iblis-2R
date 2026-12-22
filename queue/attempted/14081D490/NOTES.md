
## 2r-8hy5 (claude), 2026-12-22 09:07:32Z

# 14081D490: connection constructor over an accepted socket

Best: 8 bytes differ, all from the frame size (work/14081D490/candidate.cpp).
- A base that stores the vtable (g_141758760) first; buffers at 0x38/0x60 as `= {}` aggregates (xorps + movups +
  qword); locks at 0xC0/0x248 are InitializeCriticalSection members; list head at 0x100 sets prev then next;
  member at 0x110 is built by sub_14081CF20; the three pointers at 0x2B0 are cleared in the order 0x2B0, 0x2C0, 0x2B8
  (a ctor body, not member initializers).
- Body: sub_14081DA30(this, 0, a3, a4); then getpeername (import slot 0x1415DD0E8: socket, this+0x80, &len 0x20) and
  getsockname (this+0xA0), each with its own scoped `int nLength = 0x20` so both share rcx's home slot; then socket
  at +0x18 and _InterlockedExchange(state +0x20, 6).

Still different: the original's frame is sub rsp,0x30, ours 0x20, with no stack-argument store anywhere. Per
MATCHING_LESSONS ("Dropped stack arguments"), that looks like a fifth argument of a callee (probably
sub_14081DA30, still open) that LTCG dropped; it would need an entry in build/ltcg_dropped_args.json, which is the
owner's to add.

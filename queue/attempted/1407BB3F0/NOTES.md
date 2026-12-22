
## 2r-7a4c (claude), 2026-12-22 07:47:18Z

# 1407BB3F0 — copy an owner's callbacks under its SRW lock, then call each with (owner, &value)

Status: 8 bytes off, scheduling only (candidate.cpp). Everything else matches: the local array with 4
inline 0x48-byte entries (capacity 0x8000000000000004), the 1407BB8C0 copy, the tagged callable
(bit 0 = heap pointer), the second virtual call, and the explicit 1407BBD10 destructor call (no EH).

What's left: inside the loop the original loads `(*ppOwner)->nValue` before the `test byte [entry],1`
and stores it to [rsp+0x20] after the test; ours does the test first.
Tried: the value before or after the callable selection, a ternary at the call, a bitfield tag, a
__forceinline wrapper taking the value by value. A const int& parameter skips the copy, which is wrong.

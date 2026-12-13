
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:28:35

# 0x140FBC630 first/last key of a float array (returns 8-byte pair by hidden pointer)

Logic is clear: if nKeys (0x150) == 0 the pair is zeroed, else {pKeys[0], pKeys[nKeys-1]} (pKeys at 0x148).
The original keeps an 8-byte local in memory with a /GS cookie, zeroes it with `mov qword [rsp],0`,
then copies it out through `lea rcx,[rsp]; movsd xmm0,[rcx]; movsd [rax],xmm0`. So something takes the local's
address and the copy is a whole 8-byte struct copy.

best.cpp (85 B) keeps the local in a frame but has no cookie and copies per float.
Tried: float[2] / char[8] buffers, memcpy intrinsic out, out-pointer param, inline helper filling via pointer,
reference then copy, double-width reinterpret copies, user copy ctor. None drew the cookie.
Next idea: a vector class with a user ctor and an inlined operator= or accessor that returns const& (address-taken).

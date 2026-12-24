
## 2r-pty9 (claude), 2026-12-19 21:06:06

# 0x140B515C0 MD5 block transform

This is the standard MD5 transform on a state at +0x08 (a, b, c, d as four uints), with three tables:
message-word index bytes at 0x1415C3550, shift bytes at 0x1415C3510, sine constants at 0x1416A9400 (64 each).
It copies the 64-byte block into a local uint[16] with 16 scalar dword moves (no SSE), then runs four
16-step loops (F, G, H, I), each kept as a real loop with a down-counter and a global step index, then adds
a, b, c, d back into the state.

Shape problem, not logic: written as four separate `for` loops, the compiler fully unrolls them (2300-3000 B).
One 64-step loop with an if chain stays one loop (about 1000 B, no index-set split). Nested round/step loops
with a switch keep one inner loop but don't split the outer one (332 B, current candidate). The plain copy
loop vectorizes to movups; a little-endian byte decode stays bytewise. Untested: a step helper or function
template per round, or a copy written so it is neither vectorized nor byte-merged.

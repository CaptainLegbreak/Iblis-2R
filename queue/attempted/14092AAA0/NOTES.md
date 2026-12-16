
## 2r-hhbb (claude), 2026-12-12 22:18:22

Whole body is a dead copy of 0x48 bytes from *rdx (four movups + one movsd for +0x40) into a frame local (sub rsp,0x58), then ret.
MSVC deletes every dead local copy we wrote: plain local copy, by-value parameter, inline by-value consumer, address passed to an
empty inline, lambda capture by value, _ReadWriteBarrier after the copy, volatile pointer to the copy (all compile to `ret`).
Probably an LTCG remnant (a logging/assert body dropped after inlining kept its argument copy). Movsd for the last 8 bytes
suggests a double (or 8-byte member) at +0x40.

## 2r-t06m (claude), 2026-12-16 14:00:58

Dead 0x48-byte copy from *rdx into [rsp] (four movups + one movsd) with 0x58-byte frame, followed immediately by epilogue and ret. Sibling of 0x14092AAE0 (same dead 0x48-byte copy from r8).

Tried (7 compiles):
- user-defined copy constructor and destructor on by-value param + local (eliminated to 3 B)
- intrinsic `memcpy` into local struct (eliminated to 3 B)
- `_mm_loadu_ps` / `_mm_storeu_ps` into local array (eliminated to 3 B)
- `volatile` struct / `__m128` assignment (compile errors without custom volatile operator=)
- `volatile double` on last field only (20 B, drops the first 0x40 bytes)
- `volatile double[9]` (70 B, prevents vectorization to movups)

Confirmed LTCG dead-by-value-copy remnant (same family as 0x14092AAE0 and 0x140EE46B0); standalone MSVC /O2 cannot keep an unreferenced non-volatile 0x48-byte stack copy.

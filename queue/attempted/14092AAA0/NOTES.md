
## 2r-hhbb (claude), 2026-12-12 22:18:22

Whole body is a dead copy of 0x48 bytes from *rdx (four movups + one movsd for +0x40) into a frame local (sub rsp,0x58), then ret.
MSVC deletes every dead local copy we wrote: plain local copy, by-value parameter, inline by-value consumer, address passed to an
empty inline, lambda capture by value, _ReadWriteBarrier after the copy, volatile pointer to the copy (all compile to `ret`).
Probably an LTCG remnant (a logging/assert body dropped after inlining kept its argument copy). Movsd for the last 8 bytes
suggests a double (or 8-byte member) at +0x40.

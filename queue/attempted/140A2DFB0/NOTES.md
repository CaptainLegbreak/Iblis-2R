
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:18:04Z

pm_dx12::CopyCmdListImpl<ComputeCmdListTraits>::End, the compute twin of 0x140A2D530 (verified): flushes pending
barriers via 0x140A37810(owner) when +0x20 is set, clears +0x30, calls 0x140A1EBD0(+0x38), Close()s the list;
on failure reports through the owner's 0x140A15620 and returns that result when its first byte is set, else
returns {0,0,0}.

best.cpp is 190 bytes against 194. Left: the original computes the owner (this - 0x20) once into rsi at entry and
uses it for both calls, and both error calls return into the same stack slot ([rsp+0x40]); ours rematerialises
`lea rcx, [rdi-0x20]` and uses a second slot for the helper's result. Tried: a real secondary-base override (this
adjusted in the callee), a result variable, a local copy of the owner pointer.

## 2r-7a4c (claude), 2026-12-22 05:02:43Z

# 140A2DFB0 (ComputeCmdListTraits End, sibling of the matched 140A2D530)

candidate.cpp keeps the A15620 result in its own named local (192 vs 194 bytes).
Left: the original computes the owner pointer once (`lea rsi,[rcx-0x20]` before the pending test) and keeps it in rsi for both calls; ours saves rsi but rematerialises the owner pointer at each use.
Tried without change: End as an override in a base at 0x20 of the owner (so the owner is `this` after adjustment), and testing the pending pointer through the owner (owner+0x40).

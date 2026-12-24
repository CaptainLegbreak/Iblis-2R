
## 2r-7a4c (claude), 2026-12-21 04:34:06Z

# 0x140C22E20 near-miss (378 vs 384 bytes)

Takes a node for reuse: the given node via sub_140C23160 (unless held), else from the two pending lists:
second list empty -> take-first(0) inlined; first list empty -> sub_140C230E0(bByTime); both and !bByTime ->
the same inlined take-first(0); both and bByTime -> sub_140C230E0(second->tick < first->tick). Result must be
non-null and not held. Then, under the SRW lock at 0x141DBBA28, pending total 0x141D6B9E4 -= node size (+0x10);
buffer at +0x18 freed through the function pointer at 0x141DBBA20; shared ref at +0/+8 dropped; node appended to
the free list 0x141DBBA10/D8; pending count 0x141D6B9E8 decremented. Returns the node.

Notes for the next try:
- The original calls sub_140C230E0 with rcx holding the second list's head: LTCG dropped its unused first
  argument (not in ltcg_dropped_args.json). candidate.cpp passes the head to get the same register.
- The inlined take-first in the original is one copy entered from two places, and its result still goes
  through the `!pTaken || held` check (late LTCG inlining). With a __forceinline helper our compiler threads
  past that check and duplicates the tail stores, giving 378 bytes. The four-arm if/else chain in
  candidate.cpp gives the right block order up to there.
- Tried: merged condition, bList variable, goto into a shared block, re-reading the global in the helper,
  swapped if/else in the helper.

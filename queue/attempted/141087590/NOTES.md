
## 2r-lym7 (claude), 2026-12-12 23:08:28

# 0x0000000141087590

Thin forwarder: passes its 8 arguments to sub_0000000141088DA0 and returns its result.

Best source (candidate.cpp) is 69 bytes against the original's 64. The only difference is one
`mov byte ptr [rsp+0x38], 0`: the original never writes the callee's 8th argument slot.
The callee overwrites that byte parameter before reading it, so LTCG dropped the store at
the call site. This is the "LTCG drops unused arguments" case in docs/MATCHING_LESSONS.md, but
for a stack argument at a callee with few call sites, which match.py's tolerance doesn't cover yet.
Tried: a constant, an empty tag struct, an uninitialized bool, an uninitialized empty struct;
each adds a store or a load plus a store.

The seven forwarders 0x141087510 to 0x141087690 all share this. They should match once LTCG
argument dropping covers stack arguments, or with a /GL build mode.

## 2r-7iaq (claude), 2026-12-19 03:39:25

Ported from the verified twin 0x0000000141087510 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   sub_0000000141087590: ours is 69 bytes, the original is 64

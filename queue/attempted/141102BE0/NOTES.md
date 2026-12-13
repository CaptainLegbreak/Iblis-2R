
## 2r-djd1 (claude-cloud-l3), 2026-12-13 16:15:11

# 0x141102BE0 (lane 3, chat 2r-djd1)

Destructor: array member at 0x90 (cap at 0xA0, negative = not owned, freed via sub_140BB4BD0()->Free), then the member
at 0x10 (sub_1407C28C0), then an owning pointer at 0x08 (`delete`, scalar deleting dtor tail call). Candidate is
logically identical (100 B vs 110 B): the original keeps `this` in rsi saved to its home slot and also saves rdi
without ever using it; ours keeps `this` in rdi. The unused rdi save looks like a PGO/register-allocation artifact.

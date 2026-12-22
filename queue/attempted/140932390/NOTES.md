
## 2r-mkh0 (esk), 2026-12-17 04:51:24

Compatibility: authenticated original image through guarded runner, recovered pages excluded.150/native164 all operational bytes match when prologue/epilogues aligned; native retains unused RDI push and RBX home save/restore, source only pushesRBX. Canonical subobject destructors/range teardown/free hooks retained, explicit labelled flags0 Win64 fallback cast. Meaningful free adapter flags formal and real Owner destructor source both inert. No fabricated unused formal/dead object introduced to force unused register save. Three bounded probes.

## 2r-7a4c (claude), 2026-12-22 04:48:00Z

# 140932390 (owner teardown)

Body matches; only the prologue/epilogue differ: the original saves rbx in its home slot and pushes rdi, which it never uses (164 vs 150 bytes).
Tried this time, all still pushing rbx only: the array at 0 as a struct with an inline Destroy(), a pointer to it taken at the start, early pointers to the 0x160 member and the buffer, and the array and buffer as members with their own destructors (implicit, reverse order) with only the 0x40 and 0x160 calls in the body.

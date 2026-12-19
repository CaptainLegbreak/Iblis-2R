
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 21:49:12

# 0x140801DB0 notes (lane 2r-l4k9)

Destructor of a class with a second base at 0x10 and two intrusively counted pointers at 0x20 and 0x28.
best.cpp gives the same 183 bytes and the same instructions, but:
- ours loads [this+0x28] before the two vtable stores; the original loads it after them;
- ours keeps `this` in rdi and the pointer in rbx; the original keeps `this` in rbx (saved at [rsp+0x10]) and the pointer in rdi.
Tried: member destructors, explicit inline release calls, a Destroy(int) member, vtable stores through casts. None moved the load or swapped the registers.
Possibly a PGO or scheduling difference; worth another look once the matcher handles register swaps.

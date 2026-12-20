
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:49:56

EnTT registry clear (pools vector at 0x00/0x08 of 0x28-byte pool data: ops pointer at +0x18 whose first entry is remove(pdata, registry, first, last), pool at +0x20 with packed array at +0x20/+0x28; entities at 0x30/0x38; free head at 0x60). Pools walked from the last, then live entities released into the free list (version + 0x100000) from the end, as in 1406E6380's Destroy.
Only difference: the original loads the ops pointer (rax = [pdata+0x18]) after setting up the arguments, MSVC loads it first into r10. Member-call form and precomputed range locals don't change it.


## 2r-uct3 (claude), 2026-12-22 03:49:08Z

# 0x1403DDFF0 — weighted random pick from a table of 24-byte entries

Best source: candidate.cpp (310 bytes, same length; only rbx/rdi swapped).

- Entries at table+0x10, count at +0x18. Entry: +4 "always" byte, +0xc weight, +0x14 max uses.
- sub_1403DFB20(counts, &key) returns int* use-count (map operator[] shape); the key must be a copied local,
  otherwise the entry is reloaded from the stack slot.
- Pass 1: available = max<=0 || used<max; available+always -> return it; else total += weight.
- Seed roll: n = low*0x6AC690C5 + high; mod total (power-of-two mask fast path); store high then low AFTER the mod.
- Pass 2: available and roll < weight -> return; else roll -= weight. Returns null otherwise.
- Remaining: original keeps the zero/second-loop index in rbx and the entry/roll in rdi; ours swaps them.
  Tried shared index, pre-declared index, int roll, bool flag, non-forceinline helper, const params, unsigned total.
- Family: register assignment.


## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:33:44

# 0x140762340 (lane 2r-djd1)

Handle -> 16-byte value lookup (pool = handle >> 48 < 0x800, slot = low 32 bits, generation = bits 32-47; default
__m128 at 0x141659BE0). The candidate (inline GetPool/GetSlot, -1 check written as unsigned == 0xFFFFFFFF so it
survives) matches everything except two spots, 101 vs 104 bytes:
- the original compares `cmp dx, ax; jbe` (0x800 first), ours `cmp ax, dx; jae`;
- the original keeps the slot array base and the scaled index apart (`mov rax,[r8+5f8]`, `[rax+rdx]`,
  `[rdx+rax+0x198]`, `[rdx+rax+0x70]`); ours folds them with `add rdx,[r8+5f8]`.
Returning a validated pool and re-indexing, or a local slot-array pointer, made it longer (114/116).

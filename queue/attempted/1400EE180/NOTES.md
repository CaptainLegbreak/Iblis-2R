
## 2r-l40k (claude), 2026-12-24 03:08:34Z

# 0x1400EE180 PLAYER_InitClientPlayer (2r-l40k)

best.cpp has the whole body in D2R form (after Codex's PLAYER_InitClientPlayer): the shared-inventory reset copied from
queue/matched/1400BED40, the town check, the light from the monstats-like record at +0x4E, the seed roll for the
facing, and the tail call to 0x1400EDC10. 809 vs 778 bytes before the LTCG passes; what is left is register choice:
- ours keeps the constant 1 in ebp and the room in r14 (push r14, rdi saved in a home slot); the original keeps the room
  in rbp, uses immediates for 1, and zeroes ebx once before the inventory check, then reuses it for the two null stores
  and as the town flag (`mov ebx, 1`).
- the flags at +0x124 are one load, and, or, store in the original; ours is two read-modify-write instructions. Splitting
  into set/clear helpers or a local did not change it.
- the light call: the original reads the record (+0x4E) before it builds the "other player" flag; with the radius in a
  local first ours does the same (that is in best.cpp).

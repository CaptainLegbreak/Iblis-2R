# Lane 33b (chat 2r-l33k), 2026-12-24: sources waiting for the build 91923 image

This lane only has the 95032 image, so nothing here has been compared with 91923. Addresses were moved with `build/r95032.json`.

- `waiting/140333350.cpp` (95032: 0x14037EBD0, 672 bytes): was byte-equal on 95032 (scratch compare; the only complaint was the name `allocator`, fixed since). Needs match.py on 91923, then submit.
- `waiting/140294D60.cpp` (95032: 0x1402DCAF0, 736 bytes): same length on 95032, one register choice left. The two tables 0x14171C758 and 0x14171C820 still have their 95032 addresses.
  - In the original the second seed roll stays in r8d and the turn is `lea r11d, [r8+2]`; ours keeps both in one register (`add r10d, 2`), which moves the turn, sign, direction and image base by one register.
  - Settled: `if (type == 3) { if (!pData) return 0; return frames; } return 0;` gives the block order; the distance as a uint8_t local clamped in its own `if` gives `cmp bpl, cl`; the two direction arguments come from
    locals (y first).
  - Without effect: 4 forms of the roll, a RandRange helper, unsigned, int and separate locals for the turn, 3 forms of the mask.
- 0x14029BEF0 (95032: 0x1402DDD20, 574 bytes): was equal on 95032 with argument 0 of 0x14029D500 and 0x14029D300, which the verifier has since approved. The source is in `queue/attempted/14029BEF0/`. Match, then submit.

## Lessons from the last functions

- `test p, p; jne X` with the null path falling through into the common tail comes from an inlined helper with an early return: `if (!p) return ~0u; return p->id;`. The `?:` form and `if (p) ... else` put the tail elsewhere.
- A constant that lands in a register too early (`mov r10d, 17Ah` before a loop, stored later) goes away when the field is written as two bytes; the compiler joins them after it has placed its constants.
- Pushing on a list through an inlined helper that takes references moves the restore of a register behind the load of the old head, without a barrier.
- A state test inlined four times: `int` with `(bits & mask) != 0` gives `test [mem], imm`; `bool` gives `shr; and al, 1`.

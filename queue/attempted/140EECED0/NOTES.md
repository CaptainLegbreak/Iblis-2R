About 700 compiles. The kept source gives the original's instructions in the original's order; what is left is which
saved register holds which value, two alignment nops that follow from it, and `mov rcx, this` before the last call.

- Frame and block copies: the 16-byte destination and the three argument slices are built in memory and copied with
  movups. Plain struct copies, memcpy, casts to char[16], unions and base classes are all split into fields
  (858 bytes). Only a copy constructor written with `_mm_storeu_ps(_mm_loadu_ps())` keeps them whole (828).
- The minimum is taken through pointers (`*(n < max ? &n : &max)`), which gives `cmp r, [mem]; cmovae r, [mem]`.
- The slices are locals built in the order destinations, records, output, then copied into the argument block.
- Capacity loads the heap capacity first and then replaces it with 32.
- Register order: nCount and this land in r14/r15 as in the original as soon as one more value lives across the
  lookup loop (`pFound = nullptr; ... break;`), but then that value takes rsi. No spelling tried gives nSource rbx.
- 0x140EEF0D0 never reads its first argument and the caller sets nothing for it, so an exact match may need a
  dropped-argument entry [0] for it. Passing the record pointer, which happens to be in rcx, is the way round it.
- Family: 0x140EED590, 0x140EEDC90, 0x140EEE3A0 have the same shape.

## 2r-iyeu (claude), 2026-12-22 14:25:24Z

Every instruction equals the original except `mov rcx, this` before the last call: 0x140EEF0D0 never reads its first argument and the original
sets nothing for it, so it needs a reviewed dropped-argument entry [0] for 0x140EEF0D0. ltcg_prove.py can't prove it alone, because rcx is written for
another purpose in the same block (it still holds the first record's address). Passing that address instead moves five registers.
What settled the rest: the stream index in a one-member struct, set after the array's constructor from a layout pointer read before it; and
the grown size worked out behind a const reference to the needed count (`lea edx,[rcx+8]` instead of `[rdi+9]`).
Family: 0x140EED590, 0x140EEDC90, 0x140EEE3A0 have the same shape.

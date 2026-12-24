
## 2r-c104 (claude), 2026-12-24 00:56:37Z

# 0x14010DCF0: a unit's sound position as an offset from the player (two ints as floats, z = 0)

Everything is known; what is left is how the static path's 8-byte coordinates are copied.

- The player and the unit go through one inlined helper (coordinates, then 0x14010DAD0 for a missile when flags & 3, then two ints
  out): called with flags 0 for the player, which is why his coordinates pass through [rsp+20h] too, the same slot as the unit's.
- The sound 0xA27 branch intersects two lines (slopes 2 and -0.5) in an inlined function: `fX1 * fSlope1` must be a local used twice.
- Original, static path: `mov rsi,[rax+8]; mov [rsp+20h],rsi; mov ebp,[rsp+24h]` (x is the register's low half, y comes back from memory).
  Ours with a plain struct copy: rcx takes the 8 bytes and x is copied from it (`mov esi, ecx`), and the unit's x/y then get eax/ecx
  where the original has ecx/edx. With a member-by-member copy constructor every register is the original's, but the copy is two
  4-byte loads (candidate with `D2CoordStrc(const D2CoordStrc& t) : nX(t.nX), nY(t.nY) {}`).
- Tried: a union with an unsigned long long, int[2], copies through pointers, references and by value, the read order of x and y, a walk.

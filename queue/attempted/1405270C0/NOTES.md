
## 2r-oahk (claude), 2026-12-22 08:07:37Z

# 0x1405270C0 (2r-oahk, 2026-12-22)

Builds a style on the stack (four 16-byte colours, default-constructed from 0x1419966E8, then 3, true, null, 0), sets every colour to
{0,0,0,alpha} (alpha 0xC0 or 0xFF by a setting, / 255) and passes it on. 209 of 205 bytes, registers agree.
What gave the shapes: the default constructor `i = _mm_castps_si128(_mm_loadu_ps(...))` (movups load, movdqa stores); a zeroing
struct assignment and then the alpha store in the loop (`xorps` stays inside); the loop pointer initialised before alpha (r9/r11).
Left: the loop's zero store is `movaps [r9]` in the original (ours movups: MSVC uses movaps only where it sees the stack slot itself),
and the first colour's default store is dropped there. An index loop over the member gives movaps but is unrolled; a pointer loop never
does (about 40 forms tried). With `p` initialised at the loop instead, the first default store goes too, but p and 0xC0 change registers.

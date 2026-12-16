
## 2r-m2f8 (claude), 2026-12-16 15:39:56

# 0x000000014099FE20

`blz::vector<Elem>::reserve(size_t)` (stride `0x150`) specialized by LTCG for the global vector at `g_0000000141E527A8` (`pData` at `+0x00`, `nSize` at `+0x08`, `nCapAndFlags` at `+0x10` where bit 63 is the static/inline-storage flag).

- Exact 149 B match in size, control flow, and every instruction: only 10 bytes differ (5 instructions x 2 bytes REX+ModRM) where the original holds `g_0000000141E527B8` in `r11` from `+0x49` to `+0x88`, while standalone `/O2` allocates `rcx`.
- Signed `long long nCapAndFlags` with `>= 0` produces the exact `test; js` (149 B), whereas unsigned bitfield `bStatic : 1` or `& 0x8000000000000000ULL` produces `bt; jb` (151 B).
- Likely an LTCG artifact from specializing `this` (`rcx`) to `&g_0000000141E527A8` (note `pThis` is still passed through untouched in `rcx` to `sub_000000014099FF30`).
- Tried: struct vs separate globals, signed `long long` vs bitfield vs union vs bitmask, virtual `Allocator` class vs `void**` vtable call, nested `if` vs `&&`, local `pOld`, C++14 vs C++17, and statement reordering of `pData = pNew` vs `nCapAndFlags &= 0x7FFFFFFFFFFFFFFFLL`.

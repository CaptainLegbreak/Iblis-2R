
## 2r-8hy5 (claude), 2026-12-22 09:36:33Z

# 14094B790: resize an array of 0x210-byte entries {pData, u32 size @8, u32 capacity @0xC}

Best: 274 vs 270 bytes (work/14094B790/candidate.cpp).
- Shrink: sub_140943FD0(pData, n, old). Grow: capacity 0 -> n; else n <= capacity is enough, otherwise
  n == 0 ? 8 : n + 8 + n/2 (fail on overflow) through sub_14094E480(this, newCap).
- New entries are built in place over [old, n): dword 0 @0, -1 @8, qword 0 @0x18, 0 @0x20, -1 @0x24, bytes 0 @0x28
  and @0x30, Object_140932020 ctor @0x38, Inner_14092A8B0 ctor (0x14092A390) @0x178 (same field pattern as
  matched 14092A8B0 shifted by 8).

Still different: the original null-tests each entry pointer before constructing (placement new null check:
`lea rax,[rbx-0x24]; test rax,rax; je`), and keeps rbx at entry+0x24. Ours has no test with <new>, a vcruntime-style
noexcept placement new, or a plain inline one. Everything else lines up.


## 2r-8hy5 (claude), 2026-12-22 10:42:35Z

# 140B32BF0 (2r-8hy5)
Read(pOut, nSize, nAddress) of a region map: 0 when nAddress is 0; shared SRW lock at +0x08; walk 0x18-byte entries at +0x20 (count
dword +0x3C), each holding a refcounted region at +0x10 (refs +0x08, vtable slot 1 destroys; base qword +0x10, offset dword +0x38,
size dword +0x3C). AddRef with a null check (`lock xadd` +1, so _InterlockedExchangeAdd), release with no null check:
loop path `== 1` (cmp eax,1), found path `n - 1 == 0` (lea/test). Found when start < addr < start + size: unlock, return
sub_140B3FFA0(region, pOut, nSize, nAddress), release.
Best 283 vs 270. Left: ours keeps `&region->nRefs` in a register (rdi, with `mov edi,8` on the null path) and so spills pOut to its
home slot; the original addresses [rbx+8] directly and keeps pOut in r13. Tried manual and RAII holder forms, volatile and plain refs.

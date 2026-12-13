
## 2r-l1m2 (claude), 2026-12-13 19:53:27

Twins 0x140D5D3F0 (+0x4C, flag 0x2000) and 0x140D5D460 (+0x58, flag 0x4000): bool f(owner, handle, x, y, z).
handle->target null or expired (control block at target+8, count at +8 read as volatile/atomic: `mov eax,[..]; test`)
-> false; else node = target->+0x10 (reloaded from the handle after the check), store the three floats,
OR the flag into both masks at +0xA4/+0xA8, tail-call 0x140D593E0(owner, handle, 0).
Got right: volatile count (gives the reload and the mov/test), individual float stores emit z,x,y like the original.
Still different: (1) the original keeps the expired bool in dl and parks rdx/rcx in r9/r10 (ours: r8b, rcx->r9 only,
3 bytes shorter); (2) MSVC hoists our two ORs above the float stores; the original ORs last. A Vec3 aggregate copy
keeps ORs last but stores x,y,z. Volatile masks give load/bts/store. Getter-returning-node and source order of the
ORs changed nothing.

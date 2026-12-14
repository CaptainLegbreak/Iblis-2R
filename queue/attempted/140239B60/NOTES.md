
## 2r-8hy5 (claude), 2026-12-14 18:35:17

# 0x140239B60
Ctor: vtable 0x141723478, +8 = 0xdddddddd, intrusive list head at +0x10 pointing at itself with tagged tail (+0x18 = &head | 1), zeroes +0x20/+0x28/+0x30/+0x38, calls sub_14023A3B0(this+8), then rewrites head/tail, +8 = 0x18, +0x40 = -1, +0x44 = 0x2000. The original keeps a dead zero store to +0x18 before the tagged store and repeats the head/tail stores after the call (inlined helper bodies combined by LTCG); a plain compile drops the dead store (137 vs 144). LTCG volatile-across-call / store scheduling.

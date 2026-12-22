
## 2r-8hy5 (claude), 2026-12-22 08:06:21Z

# 140828DE0 — emplace an empty shared component for an entity (pool from Registry_1405805A0::Assure)

Best: same size, 48 bytes differ, register naming only (scripts: 828de0.py). Image: pool in rbp, registry in
r14 (r15 pushed, unused); ours: pool in r15, registry in rbp (r14 pushed, unused). Logic matches:
empty shared tmp (16-byte zero store); if values.last != values.end: value-construct at last (zeros), ++last;
else sub_1408384D0(&values, last, &tmp) then destroy tmp; sub_1405394F0(pool, e); delegates fn(inst, registry, e);
return &values.first[pages[(e >> 8) & 0xFFF][e & 0xFF]].
KEY FINDING for the release shape `lock xadd [w]; lea eax,[rdi-1]; test eax,eax` (weak count): use the form
from matched 14006BF60 — `volatile long` members, `long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
if (nWeaks - 1 == 0) pRefCount->DeleteThis();` (reload through the member). Constructing the fast-path element
by moving from tmp re-reads tmp; value-constructing it gives the image's `xor eax,eax` stores.

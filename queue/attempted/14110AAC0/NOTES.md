
## 2r-8hy5 (claude), 2026-12-14 08:02:18

Destructor body (same shape as 141106920 plus a flag at +0x60 and an owned buffer at +0x30/+0x40).
Only difference: the original stores the flag (mov byte [rdi+0x60],0) before the capacity test (cmp [rdi+0x40],0);
ours schedules the load first. A volatile store, a direct Free(pData) and statement reshuffles did not change it.
Store scheduling family.

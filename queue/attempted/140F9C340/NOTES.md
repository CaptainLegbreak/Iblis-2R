
## 2r-8hy5 (claude), 2026-12-14 07:13:38

Store merging: the original writes the zero fields at +8 and +0xC as two dword stores from ecx; ours merges them into one qword store (field reorders, a sub-object ctor, float fields and pack(4) tried). PGO static-guard layout otherwise matches; 2 bytes short.

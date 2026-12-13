
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:26:17

Same as 0x141278D90 (vtable 0x1417ED730). Allocate-and-construct wrapper in the family lane 4 (2r-l4k9) flagged (one shared null-return difference).
Best 100/101 B: `void* p = GetAllocator()->Alloc(0x20, 0x10); T* r = nullptr; if (p) r = new (p) T(); return r;`
with the constructor body storing p08, n14, n18, n10 in that order (gives the qword store at 0x14).
The original makes the zero twice (`xor ecx,ecx` in each path) and returns null as `xor ecx,ecx; mov eax,ecx`;
ours makes one zero in edx before the test. Plain `return new (Alloc()) T()` drops the null check (87 B).

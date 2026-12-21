
## 2r-8hy5 (claude), 2026-12-21 03:39:06Z

# 140A2A700 — texture size query (fills a D3D12 desc via 140A20740, then GetResourceAllocationInfo, slot 25)

Best: candidate.cpp (member function returning a 16-byte struct; 14 bytes off). Matches: GS frame, byte test
of the helper's result (`(char)tResult.nCode`), zero result via 16-byte store, `<= 0x10000 ? 0x10000 : 0x400000`.
Left: (1) argument copy order (original moves rcx->rdi first, then r8->r9, then rdx->rbx); (2) stack slots of the
helper's extra block and the allocation info are swapped (original: extra at rsp+0x38, info at rsp+0x48).
Tried: local declaration orders, align(8/16) on the extra local, a free function with explicit result pointer.

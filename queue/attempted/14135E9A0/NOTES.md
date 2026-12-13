
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:32:31

# 0x000000014135E9A0

Destructor: Unregister(owner = sub_14131BF80(this), &m_handle at +0x10), then the std::shared_ptr member's release.
best.cpp (free-function form with `SharedPtr* pHandle = &pObject->tHandle;` first) matches everything up to the weak
count: the original tests the weak decrement as `lock xadd [rbx+0xc], edi; lea eax,[rdi-1]; test eax,eax`, ours
folds it to `cmp edi, 1` (2 bytes shorter). Tried `_InterlockedDecrement(&w) == 0`, `!_InterlockedDecrement(&w)`,
`_InterlockedExchangeAdd(&w,-1) - 1 == 0`, and the STL-shaped Decref/Decwref members with unsigned counters and a
real destructor + member shared_ptr destructor. Possibly a PGO codegen difference.

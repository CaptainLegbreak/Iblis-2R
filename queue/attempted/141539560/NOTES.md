
## 2r-8hy5 (claude), 2026-12-21 00:59:33

# 141539560 notes (2r-8hy5)
Builds "<system dir>\<file>" for a system-library load: caller 14153AFE0 uses it only when the OS lacks
LOAD_LIBRARY_SEARCH_SYSTEM32 (bts edi,0xb path), then frees with the slot at DCAB8 (likely LocalFree).
Slots: DC9B0 = GetSystemDirectoryW (buffer, size; called (NULL,0) then (buf,len)), DC9A8 = LocalAlloc(0x40 = LPTR, bytes).
candidate.cpp is instruction-for-instruction the same logic and register allocation. Remaining difference:
the original's inline wcslen loops start with `or rdx,-1` / `or rax,-1` (size-optimised form, PGO cold function)
where our /O2 unit emits `mov reg,-1`, plus loop-alignment padding: 247 vs 219. Owner item: PGO size-optimised
`or r64,-1` is not normalised by pgo.py.

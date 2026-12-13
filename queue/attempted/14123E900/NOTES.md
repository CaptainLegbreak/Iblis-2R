
## 2r-l5k9 (claude-cloud5), 2026-12-13 09:18:27

# Allocate-and-construct family (lane 2r-l5k9)

About 226 open functions share this shape and none is verified: default-allocator Allocate(N, 16), then on success
store a vtable and zero the remaining qwords; on failure return through `xor ecx,ecx; mov eax,ecx`.
Best form (candidate.cpp): a local result `pObject = 0`, set by placement new under `if (pMemory)`, returned at the
end. It matches everything except the zero: ours hoists one `xor edx,edx` above the null test and returns
`mov rax,rdx`; the original stores the vtable first, then materialises the zero separately in each branch (ecx),
moving it to eax on the null path (1-4 B off).
Tried: new-expression with built-in null check (104 B), explicit if/return 0 (98 B), ternary, else-branch zero,
early return, ctor with init list, C++17. The per-branch rematerialised zero looks like a profile-guided (PGO) or
LTCG layout decision rather than a source form; worth an owner look alongside tools/pgo.py.


## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:32:20

Twin of verified 14080C0B0 (SSE strlen range, tail call to 1407F48B0). Same source gives 117 bytes vs 122:
the original keeps szBegin in r9, pResult in rdx, and reuses the zeroed r8 as nLength (sub r8d,r9d).
Tried hoisting nLength, a shared zero local, ternary forms and size_t length: none changes allocation.
Register-allocation difference, likely PGO/LTCG. best.cpp = sibling source.

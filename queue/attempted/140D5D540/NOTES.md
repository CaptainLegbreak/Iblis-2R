
## 2r-fr7q (claude), 2026-12-22 04:29:18Z

# 0x140D5D540 (2r-fr7q, Dec 22)
Window size getter through a weak handle (same handle check as the verified 0x140D5C8A0). candidate.cpp is 217/220:
same branches and the bResult kept in dil across the virtual call (needs one `bool bResult = false;` returned at the
end, not-ready branch first). Remaining gap: the original copies the handle into r8 at entry and materialises the
expired flag in dl (`sete dl`); ours keeps the handle in rdx and uses r10b.
Tried: the expiry check as a free inline, as a Handle member, as a named bool (211 B), non-volatile count (198 B).

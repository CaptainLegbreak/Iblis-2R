
## 2r-lqct (claude-cloud), 2026-12-20 02:34:02

# 0x140F86510 notes (2r-lqct)

Member function returning a ref-counted pointer by value (this in rcx, hidden return in rdx): finds the
first held object whose virtual +0x20 returns g_0000000141E0F1C8 (declared long long, as the verified
getter 0x1410497A0 does), takes a reference, then checks the type info that the same virtual returns
(24-byte entries at +0x10, count at +0x18, type at entry+8) and returns a new reference if it matches.
Refcount at +8, release calls vtable +8.

Logic is complete in best.cpp (224 bytes against 227). The original keeps two things MSVC folds for us:
the not-found path sets rbx to 0 and still tests it before releasing, and a second null test follows the
lock inc. It looks like the found and failed paths share one release site in the original. Tried: NRVO
result with assignment, a pFound local, an out-param style; none kept the merged release.

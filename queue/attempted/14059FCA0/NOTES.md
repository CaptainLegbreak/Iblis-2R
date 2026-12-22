
## 2r-7a4c (claude), 2026-12-22 06:59:48Z

# 0x14059FCA0 (swap two 0x70-byte records through a temporary; family of matched 0x14059FB80 / 0x1405A26B0)

candidate.cpp is the right size and equal but for one instruction's place: the image loads the -1 used by both
releases (`mov ebx,-1`) after `test rcx,rcx; je` (only when the old reference is non-null); ours loads it before the
loads of the temporary's reference. The first move-assign is the call to 0x1405A26B0, the second is the same body
inlined (old reference read first, then the temporary's, then the stores), and the temporary's destructor keeps
the `nRefs - 1 == 0` form.
Tried: the old reference read first (fixed the loads), the release as nested ifs, `_InterlockedDecrement`.

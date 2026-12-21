
## 2r-cl07 (claude), 2026-12-21 05:50:07Z

# 0x140850F90 notes (2r-cl07)

True when a path names a ".texture" file (extension found after the last '/' or '\\', a leading dot not counting)
under one of the four HD art folders in the table at 0x1417596F0, and has no '$'. The '$' scan and the compares are
the engine's own inline helpers (a find-character loop and a compare-n loop), not the CRT calls.

candidate.cpp matches every instruction; only the rbx save slot differs (`[rsp+0x10]` in the original, `[rsp+8]` in
ours), the open home-slot family in docs/MATCHING_LESSONS.md. Tried: a member function, an empty tag first
parameter, extra unused parameters, and a dead release-build check (the protobuf DCHECK trick).

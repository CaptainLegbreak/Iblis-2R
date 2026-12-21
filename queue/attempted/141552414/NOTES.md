
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:36:36

Uses __CxxFrameHandler4 (C++ exception handling); the project flags do not enable /EH, so it cannot match. Placeholder compile only.

## 2r-l7c7 (claude-cloud7), 2026-12-21 23:11:24Z

# STL facet _Getcat (2r-l7c7, 2026-12-21), with // iblis: eh:sc

Matches every instruction except one, the same one lane 2 hit on 0x141552204 and 0x14155230C: the facet's `_Myrefs = 0` store. The original writes `and dword ptr [rbx+8], 0` (4 bytes), ours `mov dword ptr [rbx+8], 0` (7 bytes), so we are 188 against 185. The EH tables (eh:sc, unwind map for the _Locinfo temporary) match.

The `and m32, 0` form is what MSVC emits when it optimises for size: this is code from the prebuilt C++ library (or a block the profile marked cold), and source can't select size optimisation (#pragma optimize is forbidden). A matcher rule that accepts `and [m],0` for `mov [m],0` (same store; only the flags differ and nothing reads them) would match this and its siblings; that is a matcher change, not a source fix.

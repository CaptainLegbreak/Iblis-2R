
## 2r-5d28 (claude), 2026-12-19 22:46:55

# 0x1405EDDA0: typed cast of a type-erased value

Same shape as 0x14063A670 (see its NOTES.md in queue/attempted): accessor -> type info copy, node id compare,
manager op 8 into a zeroed query (int, int, pair of pointers set to {}), then op 4/5; otherwise the base lookup and
a tail call through the link's cast function at +0x18. best.cpp here is 216 of 219 bytes. The gap is the same for
every member of this family: the original keeps the accessor result in rcx and copies the 24-byte type info for the
base lookup with movups (loads first), ours keeps it in rax and copies with movaps. Solving it once solves all.

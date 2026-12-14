
## 2r-38pl (claude-cloud), 2026-12-14 15:43:01

# 1409B7350 lessons
- Scalar deleting destructor: vtable 0x1417614A0; if +0x120 set, 0x1409B7940(?, 0x1409B73E0(this)) and clear +0x120; base destructor 0x1409B3810; free via the default allocator's slot 4 when flags & 1.
- Blocked on LTCG: the call to 0x1409B7940 never sets rcx (the callee overwrites rcx before reading it: `lea rcx,[rip+...]` first). Needs a manual dropped-args entry {0x1409B7940: dropped [0]} with owner approval; then the body above should be close.

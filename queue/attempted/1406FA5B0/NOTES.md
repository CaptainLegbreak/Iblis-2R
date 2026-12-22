
## 2r-l11q (claude), 2026-12-22 08:09:04Z

Built from 0x1406FB430's best source with an inlined emplace of a 0x290-byte component (0x1406FC690 copies it, 0x1406FD390 grows). Two things
are left: the end() wall described in 0x1406FAFF0's notes (one instruction), and the reference to the component, which the original
computes at the top of the loop (`raw - 0x290 + offset`, spilled to [rbp+0x67]) and ours at the call. Forms tried: that one source only.

## 2r-m2zg (claude), 2026-12-22 12:21:25Z

# 0x1406FA5B0

candidate.cpp has the right code; it waits for the owner (docs/notes/claude.md has the list).

- The match drops argument 0 (counted from 0) of 0x00000001406FC690, which is proved (the callee never reads it, no call site sets it) but
  not yet in the reviewed table build/ltcg_dropped_args.json.

## 2r-m14k (claude), 2026-12-22 13:03:59Z

2r-m14k: EQUAL, waits only for one entry in build/ltcg_dropped_args.json: 0x00000001406FC690 argument 0. None of its 5 direct call sites sets rcx between the previous call or branch and the call; the callee writes rcx before reading it and reads rdx and r8. Submit this source as it is once reviewed.

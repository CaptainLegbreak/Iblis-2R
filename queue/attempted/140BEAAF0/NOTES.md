
## 2r-7a4c (claude), 2026-12-22 07:43:43Z

# 140BEAAF0 — capture up to 128 stack frames of a thread (140BEDBF0) and print them (ERRORMANAGER_PrintFrames)

Status: the logic matches (candidate.cpp): an array of 128 Obj_140BEA660 built with its ctor loop; the
skip count +1 when there's no context and it's the calling thread; the count clamped to 128.
Arguments: (threadId, context, output, user, bool, bool, int skip).

Blockers:
- 140BEDBF0 takes five arguments, and the original never sets r9 (the 4th) for it: LTCG dropped it.
  build/ltcg_dropped_args.json has no entry for 0x140BEDBF0, so match.py can't strip our setup.
  Needs a drop entry for 0x140BEDBF0 argument 3 (0-based).
- The original frame is 16 bytes bigger (array at rsp+0x50, cookie at +0x2050 of 0x2060); ours puts
  the array at rsp+0x40. This may come from the same dropped-argument build.
- r14/r15 roles in the final call differ slightly (check after the drop entry exists).

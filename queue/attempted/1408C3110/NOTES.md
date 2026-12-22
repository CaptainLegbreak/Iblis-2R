
## 2r-m2zg (claude), 2026-12-22 12:01:28Z

# 0x1408C3110

candidate.cpp has the right code; it waits for the owner (docs/notes/claude.md has the list).

- The match drops argument 0 (counted from 0) of 0x00000001408C55B0, which is proved (the callee never reads it, no call site sets it) but
  not yet in the reviewed table build/ltcg_dropped_args.json.

## 2r-m14k (claude), 2026-12-22 12:20:38Z

Equal as it is; it only waits for 0x1408C55B0 / argument 0 in the reviewed table (removed setup: +0x197 mov rcx, rax).

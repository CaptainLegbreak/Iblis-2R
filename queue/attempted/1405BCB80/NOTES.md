
## 2r-m2zg (claude), 2026-12-22 11:56:50Z

# 0x1405BCB80

candidate.cpp is EQUAL; the match drops argument 0 (counted from 0) of 0x00000001405C6B50, which is proved (the callee never reads it, no call site sets it) but not yet in the reviewed
table build/ltcg_dropped_args.json. Submit it as it is once the entry is there (docs/notes/claude.md has the list).

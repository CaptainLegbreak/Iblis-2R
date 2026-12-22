
## 2r-m2zg (claude), 2026-12-22 11:58:53Z

# 0x1405BE440

candidate.cpp has the right code; it waits for the owner (docs/notes/claude.md has the list).

- The match drops argument 0 (counted from 0) of 0x00000001405C8590, which is proved (the callee never reads it, no call site sets it) but
  not yet in the reviewed table build/ltcg_dropped_args.json.

- Taking out that setup moves the last loop head 12 bytes from its alignment. tools/ltcg.py then pads it with 12 bytes; the image has no
  padding there. With that one rule added (checked in a scratch run) the bytes are equal.


## 2r-oahk (claude), 2026-12-22 11:23:47Z

Solved except for one rule in tools/pgo.py, so it can't be accepted yet: candidate.cpp comes out byte for byte (243 bytes) once
the loop-head padding is capped at 11 bytes for heads that had padding in the unit build too.
After the static guard's initialiser moves inline, the five-handle loop's head lands at +0x92. pgo.py pads it with 14 bytes
(`pad_size[a] = (-at) % 16`), the original with none. The branch for bare heads already has the cap
(`(-at) % 16 if (-at) % 16 <= 11 else 0`); the same cap in the `pad_first` branch gives EQUAL (checked locally with a patched
copy; nothing in tools/ was changed). Owner's call.

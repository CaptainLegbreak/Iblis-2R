
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:41:44

Per-difficulty capped event counter. Layout: three 0x180-byte difficulty records at 0x6750 (level field at +0x114, so 0x6864), current difficulty at 0x6BD0, counters at 0x15E68 (overflows), 0x15E6C (kind-1 overflows), 0x15E70 (count), 0x15E74 (kind-1 count). Caps: kind 0 table 0x14165BC18, kind 1 table 0x14165BBC0, kind 2 table 0x14165BBE0, indexed by the level; other kinds always count. Returns true on overflow.
Logic matches; block layout does not: the original loads the cap for kinds 0/2 and jumps to one shared compare, and its default case sets (inc 1, over 0, under 1) then tests kind == 1 to share the kind-1 tail. Tried returning from each case, and computing bUnder per case then applying it once; neither gives that layout. The registry has no entry for this function's listed length (match.py says the original continues past ours).


## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:32:37

# 0x140FBB530 (constructor that registers with the current context)

Blocked on a dropped argument: the original calls 0x1407EEF60 without setting rcx (its first parameter, pUnused in
the verified source, is never read). Ours emits `xor ecx,ecx`. Needs arg 1 (0-based 0) of 0x1407EEF60 in
build/ltcg_dropped_args.json, which is the user's call. Everything before that call matches.
Also still to fix after that: the original stores the dwords at +8 and +0xC separately; ours merges them into one
qword store (try putting them in a sub-object).

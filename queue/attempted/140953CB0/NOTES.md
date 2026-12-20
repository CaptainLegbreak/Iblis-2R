
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:39:49

# 0x140953CB0 (look a key up in the owner's shared block)

best.cpp is exact except the frame: the original reserves 0x30 (ours 0x20), which shifts every rsp offset by 0x10.
No local uses the extra 16 bytes. A likely cause is a fifth stack argument of 0x140F059B0 that LTCG dropped (its
setup gone, the frame kept); if so it needs a user-approved entry in build/ltcg_dropped_args.json (arg 5, 0-based 4)
plus passing a fifth argument here. The ternary form matters: it returns 0x140F059B0's bool directly.

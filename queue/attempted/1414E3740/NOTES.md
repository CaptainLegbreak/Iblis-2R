
## 2r-s48u (claude-cloud-l2), 2026-12-22 07:40:57Z

# 0x1414E3740 (lane 2, chat 2r-s48u)
Bucket search of the chained hash set keyed by a message (callers 0x1414E3350, sibling 0x1414E3810). candidate.cpp matches
the whole body (12 bytes differ). Key equality is written key-first: hash(key)==hash(node key), kind, name compare
(memcmp of the shorter length, then (int) size difference), then 0x1414FBBF0(key type[1], key type, node type[1], node type).
Prototypes are on one line, so the multi-line marker problem that 2r-q7hd hit doesn't apply.
Only difference left: the image's frame is 0x40, ours 0x20 (so the three home-slot saves move by 0x20). Most likely
0x1414FBBF0 takes one or two more (unused) stack arguments that callers still reserve room for, as with 0x140293F90 [4].
Check 0x1414FBBF0's prologue and its other call sites; if it has unused trailing arguments, declare them and this matches.

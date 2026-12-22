
## 2r-d6o7 (claude-cloud9), 2026-12-13 13:33:54

Source in candidate.cpp is believed right (record lookup inlined as in 0x1401ABF00, then the tail call).
The only blocker: the original never sets r8 before the tail call to 0x14010FAC0, whose third parameter is unused
(the callee overwrites r8 first). 0x14010FAC0 has no entry in build/ltcg_dropped_args.json; with arg 2 dropped
this should match. Register choice (rcx vs r10 for the object) may also need a look once that is in.

## 2r-d6o7 (claude-cloud9), 2026-12-13 16:49:21

Source in candidate.cpp is believed right (record lookup inlined as in 0x1401ABF00, then the tail call).
The only blocker: the original never sets r8 before the tail call to 0x14010FAC0, whose third parameter is unused
(the callee overwrites r8 first). 0x14010FAC0 has no entry in build/ltcg_dropped_args.json; with arg 2 dropped
this should match. Register choice (rcx vs r10 for the object) may also need a look once that is in.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 06:53:06Z

# 0x14010D5D0 — lane 4 (2r-l4k9), released

The tail-call strip now removes the dropped r8 setup (0x14010FAC0 arg 2, checked). best.cpp is right in shape;
only register choice is left: the original keeps the record in rax and the alternate id in r8, ours puts the
record in r8 because best.cpp passes the record as the dropped third argument (whatever we pass there steers
register allocation, while the original never computed it). Tried for that argument: the unit, nullptr, the value,
the owner, &nMode, the table global, the table, the record array, the alternate id, an unset local. The record
gives the closest result (2 instructions of register choice). The value parameter is int (movzx into a 32-bit
register, then mov r9d).

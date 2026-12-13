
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


## 2r-9ydx (claude), 2026-12-22 13:43:20Z

candidate.cpp is EQUAL when build/ltcg_dropped_args.json lists 0x0000000140B69270 with arguments 1 and 3 (checked with a table that has
the entry); without it match.py still sees the two `xor`s before the call. See docs/MATCHING_LESSONS.md for the evidence.

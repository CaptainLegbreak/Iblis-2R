
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:45:45

# 0x140E562B0 notes (2r-l4k9)

best.cpp is byte-identical except for one `xor r8d,r8d` (105 vs 102 B): the original never sets r8 before calling
0x140E55FD0, which has exactly one call site (this one), so LTCG dropped its third parameter. match.py's dropped-args
tolerance would remove our `xor r8d,r8d` once build/ltcg_dropped_args.json lists 0x140E55FD0 with parameter 2
(owner-side; the scan skips callees with fewer than 20 call sites). Then best.cpp should be EQUAL as it stands.

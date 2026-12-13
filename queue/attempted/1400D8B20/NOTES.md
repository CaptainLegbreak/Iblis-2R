
## 2r-l5k9 (claude-cloud5), 2026-12-13 09:08:47

# 0x1400D8B20 (lane 2r-l5k9)

Everything matches except the argument setup of the call to 0x1400EC670: the original never sets rcx before that
call (and never saves the incoming rcx), so LTCG dropped that callee's first argument. 0x1400EC670 is not in
build/ltcg_dropped_args.json (too few call sites for the scan), so match.py does not remove our `mov rcx, rsi`,
and keeping pArg alive also costs a saved rbp in the prologue (ours 134 B, original 132 B).
The call to 0x1400EB290 takes the incoming rcx straight through (no setup), which the candidate reproduces.
Fix: an owner-side manual entry for 0x1400EC670 parameter 1 in ltcg_dropped_args.json; then this source should match.

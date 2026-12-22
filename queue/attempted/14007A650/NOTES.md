
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 06:20:01Z

# 0x14007A650 (lane 4, 2r-l4k9)

best.cpp is equal except one instruction: the tail call to 0x140155510 (verified prototype, called with nullptr as in 0x14015BDF0) keeps our `xor edx, edx` for the second argument. build/ltcg_dropped_args.json already drops that argument (index 1), but tools/ltcg.py strip() only looks at `call` instructions, so a tail call (`jmp rel32` to the callee) keeps its setup. With the strip extended to tail calls this should be EQUAL (94 - 2 = 92). Matcher change, not made here.

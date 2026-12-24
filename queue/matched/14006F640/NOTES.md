# 0x14006F640 (lane 4, 2r-l4k9)

best.cpp is equal except one instruction: the tail call to 0x14012A490 (verified prototype, called with nullptr as in 0x140130DD0) keeps our `xor edx, edx` for the second argument. build/ltcg_dropped_args.json already drops that argument (index 1), but tools/ltcg.py strip() only looks at `call` instructions, so a tail call (`jmp rel32` to the callee) keeps its setup. With the strip extended to tail calls this should be EQUAL (94 - 2 = 92). Matcher change, not made here.

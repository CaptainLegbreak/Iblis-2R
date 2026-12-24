
## 2r-lym7 (claude), 2026-12-12 22:51:42

# 0x140D4E530

Calls sub_140D23CD0(param4, param1, param2, param3, &out) and returns out (32-bit, zero-extended),
or -1 unless the result is 0 or 22. The original keeps out in param 4's home slot ([rsp+0x58], frame 0x38)
without first storing r9 there. Ours either puts a local at [rsp+0x30] (frame 0x48, 4 bytes differ)
or, when &param4 itself is passed, spills r9 into the home slot first (63 B).
Most likely the original passes &param4 and LTCG proved the callee writes it before reading,
so the spill was dropped. Tried 32/64-bit param, callee and local types, and an uninitialised local.
Best source: the separate-local form (4 bytes differ, frame size only).


## 2r-s48u (claude-cloud-l2), 2026-12-13 09:44:18

setjmp-guarded step: `if (_setjmp(pDecoder->tJump) == 0) { r = 0x1409D8FD0(&state, ?, pDecoder); if (!bDone) 0x1409D9C90(pDecoder); } else r = 0x40;`
with a volatile result (#pragma intrinsic(_setjmp) gives the `mov rdx, rsp` frame argument). The only difference left is
the callee's second argument: the original never sets rdx (LTCG dropped an unused parameter), ours sets it (xor edx,edx).
0x1409D8FD0 is not in build/ltcg_dropped_args.json (too few call sites for the scan?). Adding
{"0x00000001409D8FD0": dropped [1]} would make this candidate match; that list is the owner's call.
An uninitialised local for that argument keeps the length off (it gets a stack slot because of setjmp).

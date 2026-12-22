
## 2r-oahk (claude), 2026-12-22 10:19:20Z

# 1406776D0 notes (2r-oahk)
- Every instruction is right except one `xor edx,edx` too many before the call of 0x1402537A0: LTCG dropped that callee's second argument (its body writes rdx before it ever reads it, and this site leaves rdx unset). It needs an entry for argument 1 of 0x1402537A0 in the reviewed `build/ltcg_dropped_args.json`; this source should be equal then. 0x140213940 waits for the same one.
- `movzx eax,dl; movzx ecx,al` comes from an `unsigned char` parameter passed to a callee whose own parameter is an `unsigned char`.

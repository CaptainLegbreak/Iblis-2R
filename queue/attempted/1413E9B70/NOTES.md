
## 2r-8hy5 (claude), 2026-12-21 03:42:15Z

# 1413E9B70 — lite SerializeWithCachedSizes: strings 1 and 2, repeated string 3 (140A7C5C0), uint32 4, unknown bytes

Best: candidate.cpp. Body matches instruction for instruction (byte has-bit tests as in the tree). Only the
prologue/epilogue differ: the original pushes rbx/rsi/rdi and keeps rbp in home slot 3, never touching home slots
1-2; ours saves into home slots with mov. Same as 1413E8800. Probably the profile marked these cold and they were
built for size (pushes), which no allowed source change reproduces. Owner-side item: push-style prologues.

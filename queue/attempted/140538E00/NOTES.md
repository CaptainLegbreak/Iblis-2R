
## 2r-cl07 (claude), 2026-12-22 08:44:29Z

# 0x140538E00
swap(entries[i], entries[j]) for 0x30-byte entries at this+0x38: {float, float pair (movsd), int, optional 16-byte
value with engaged byte at 0x20}. It saves entry i in xmm1/xmm2/r10d/r11b/xmm6, calls 0x140539AE0 (entry
operator=, i = j), then writes the saved copy into j with the optional's assign/construct/reset logic.
Blocked: xmm1, xmm2, r9, r10 and r11 stay live across the call to 0x140539AE0, which is LTCG register knowledge of
an open callee. Match 0x140539AE0 first, then define it `static __declspec(noinline)` with its marker in this unit
(docs/MATCHING_LESSONS.md). Progress on 0x140539AE0 (106 bytes, frame 0x28): the image's optional assignment is
non-trivial (it reads an uninitialised 16-byte local, `movaps xmm0, [rsp]`, on the source-empty path), so it is not
std::optional of a trivial type (that gives 38 bytes) nor a hand-written assign/construct/reset (59-84 bytes);
likely a by-value temporary copy whose value is spilled. The entry's pair is a 2-float struct (movsd).

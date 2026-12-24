
## 2r-w2zu (claude), 2026-12-12 21:53:16

The callee 0x140A54280 is ICU's UTRIE2_GET16-style lookup (trie at owner+0x20, code point in edx, BMP fast path below
0xD800, lead-surrogate offset 0x140, supplementary index at +0x1040, high-value/error slots at +0x2C/+0x30/+0x18).
This function is `n = Get(pRange, c); return n < pRange->w10 || pRange->w18 <= n;` with the code point (edx) passed
through untouched. The original keeps pRange in r10 across the call (the compiler knew the leaf callee leaves r10
alone); ours saves it in rbx (push rbx, 49 B vs 47 B). Untried: defining the callee in the unit before this function
so the compiler can see which registers it uses.

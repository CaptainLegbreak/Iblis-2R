
## 2r-l38k (claude), 2026-12-30 11:05:12Z

2r-l38k, 2026-12-30: 21 of 111 instructions off. The logic, the array's Resize and the shared text's Length()/Data() are equal. Left: the image keeps the entries' base (r14) and three times the index (rsi) apart, both made before the null
test, and writes [r14+rsi*4]; it also saves r15 without using it, so the entry's address was probably folded into its three uses after registers were given out. Ours makes one pointer. 25 ways of indexing, references, views and mixed use
of base and reference didn't change that.

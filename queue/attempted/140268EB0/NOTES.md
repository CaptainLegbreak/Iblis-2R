
## 2r-fr7q (claude), 2026-12-22 05:27:57Z

# 0x140268EB0 (2r-fr7q, Dec 22)
Move constructor of a vector of 0x8C-byte trivially copyable records (capacity's top bit = fixed storage). The
steal path matches apart from this/end in rsi/rdi. The capacity in the copy path must be one qword store
(`*(u64*)&cap = n & 0x7FFF...`). Remaining 364 vs 348: the copy loop folds into one index register
(`movups [rdx+rbx]`), the original keeps pOut and bumps it first (`lea rax,[rax+0x8C]`, stores at [rax-0x8C]):
the known element-copy-loop blocker (see the claim notes on 0x140183450 and kin). Tried ++pOut/++p orders,
`*pOut++ = *p`, a separate destination local.

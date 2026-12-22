
## 2r-m14k (claude), 2026-12-22 18:12:49Z

# 0x140177040 (2r-m14k, 2026-12-22)

6 bytes: before the call of 0x1400A0460 the original has `lea ecx, [rdx+7]; movzx ebp, al`, ours the other way round. All else is equal (one reviewed dropped argument). The unused parameter
is needed (it moves the local one home slot up). 11 spellings of SetPanel's head and automut depth 1 have no effect on that pair.

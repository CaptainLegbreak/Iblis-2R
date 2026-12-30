
## 2r-l41k (claude), 2026-12-30 20:31:22Z

# 0x14043DC60 (2r-l41k, Dec 30)
Every instruction is right; two registers are swapped over the whole function: the original has the difficulty in edi and the owner's x (saved late into the
first home slot) in ebp, ours the other way round (15 bytes). What helped: the roll returns unsigned int, its limit is a plain int by value, the difficulty is a
64 bit index. Tried: other types of the difficulty, every order of the three reads, a helper for the parameter, a helper for one or both places, a local for the
owner's x, the function returning the next frame as the Debug build does (EEBA50), about 6,000 steps of the walk.

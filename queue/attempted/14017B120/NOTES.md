
## 2r-8hy5 (claude), 2026-12-14 17:42:46

# 0x14017B120
Looks up a constant 64-bit key (0x838E27F92C679132; hash folded to 0x8CFA4CD5C8419DED) in the hash table at g_141EF6918 ({count, buckets}; node: next, key at +8, value at +0x10), reads value->+0x10->int (0 if missing), then returns sub_1400A03E0(11) && value == 3. The original keeps the value in edx across the call to sub_1400A03E0 (LTCG knows the callee leaves it); a normal compile has to save it in a callee-saved register, so this is the LTCG volatile-across-call family.

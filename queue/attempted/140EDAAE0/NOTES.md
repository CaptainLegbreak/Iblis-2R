
## 2r-9zy1 (claude), 2026-12-20 13:03:13

# 0x140EDAAE0: object of an id in pooled storage (exact 93847 pair 0x1417288A0, no 93847 source)

Logic in candidate.cpp is right: FindId returning the stored npos g_141D38140 (the original returns the default
0x141D38150 straight from the not-found path and compares only the found index with npos), then groups (0x38) ->
pools (0x98, count +0x94) until the index fits; a dense pool (+0x38 == +0x94) gives data +0x30 + index * stride
+0x3C, else the index-th live slot in the flag array (+0x20, stride +0x2C), counted with a cmove.
274 vs 295: the original saves three registers (rbx, rsi, rdi: pools base in rbx, group count in edi, groups in rsi),
aligns the FindId loop, keeps the pool index zero-extended in r9 and recomputes &pools[i] on the found path; ours
keeps the pools base in r11 and the pool pointer from the loop. A goto out of both loops (found: GetObject(&pPools[i]))
strength-reduces the inner loop into a pointer walk (293 bytes, further off).

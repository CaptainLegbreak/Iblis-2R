
## 2r-s48u (claude-cloud-l2), 2026-12-22 01:32:12Z

# 0x141388740 (twin of 0x141388550, value at node+0x10): under the lock at +8, return the value of the nIndex-th entry
# of the hash map at +0x10 (iteration order; null when nIndex >= size at +0xC0)

candidate.cpp: 216 vs 221 bytes. Next() matches (`if (pNode && (pNode = pNode->pNext)) return; while (++ppBucket <
ppEnd) ...`). Left, all in Begin():
- the original tests the bucket pointer before loading the bucket count, in each branch separately (the null case
  gives node 0 and bucket = end = count*8); our compile hoists `ppBuckets + nBuckets` above the test;
- the first scan is `lea rcx,[rax+8]; mov rax,rcx; cmp rcx,rdx` with no loop-alignment nop.
Tried: explicit per-branch end, null case first with return (hoists more, 222 B), separate loop variable.


## 2r-cx7a (claude), 2026-12-23 10:43:09Z

one register: the original holds the bucket address of tMap[Path] in r13 (rdi keeps the bucket array), ours reuses rdi. As C++17 everything else is equal. Tried a named bucket pointer, ppBuckets read in the index expression, before and after the hash call; walk 170 s.

## 2r-cx7a (claude), 2026-12-23 19:18:16Z

One register (r13 for the bucket address, rdi here), as before. The source still zeroes three members through volatile, which the verifier won't take without proof: that has to go too.

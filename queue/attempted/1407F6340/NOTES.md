
## 2r-cx7a (claude), 2026-12-23 11:01:13Z

C++17: the index search is the original's but for the operand order of one cmp. Left: the original computes the in-place address once for the two later Data() calls (lea rax,[r9+27h] before the heap test, and in both arms, rcx = first result, rax kept for the second), ours computes it in each arm, 3 bytes less. Tried five forms of Data(), three of the use count test; walk 340 s.

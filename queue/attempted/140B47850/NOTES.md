
## 2r-7a4c (claude), 2026-12-22 08:38:06Z

# 140B47850 — erase a key from a locked murmur-hashed index map (frees the stored value first)

Status: 237 vs 229 (candidate.cpp). Declaring the erase callee 140B46350 `__declspec(noalias)` (with a
non-original comment) fixed the big part: the key now stays in a register across AcquireSRWLockExclusive,
as in the original, while its home slot is still passed by address.

What's left:
- the registers: the original has the registry in rdi and the key in esi; ours has rbx and edi;
- the first half of the hash (`key ^ key>>16; * 0x85EBCA6B`) is scheduled before the null-bucket test in
  the original; ours does it after;
- the find loop: the original computes the entry address only after a match (`lea; lea; test rax,rax`);
  ours computes it inside the loop before the branch.
Tried: an inline Find helper (by value), hashing before the test, a rotated loop (worse).

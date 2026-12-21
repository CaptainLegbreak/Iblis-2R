
## 2r-8hy5 (claude), 2026-12-21 04:36:38Z

# 1413872A0 (locked hash lookup)

Lock at +0x40 (Lock(int) slot 1, Unlock slot 2), buckets count +0x138, array +0x140,
nodes {pNext, nKey, pValue}, fmix64 hash.

Tried: plain Lock/Find/Unlock (122 bytes off, same size, register roles swapped:
ours lock in rdi and key in rbx, original lock in rbx and key in rdi with rdi reused
for the result); scoped guard struct (111 bytes off, branch layout differs at +0x2e).
Likely PGO block layout. Released.


## 2r-m2f3 (claude), 2026-12-16 15:01:49

# 0x0000000141324D80 — Blocked on unlisted LTCG dropped argument on 0x140069FB0

## Summary
This function is a hash-map erase method (`HashMap::Erase(const StringView* pKey)`):
1. Returns `false` if the bucket table (`+0x08`) is null.
2. Hashes the key via `0x140064860(pKey->pData, pKey->nLength)`.
3. Looks up the predecessor pointer in the masked bucket (`nHash & (nBucketCount - 1)`) via `0x140069FB0`.
4. If the found node is non-null, saves `pNext`, destroys the node's value (`+0x08`) via `0x14084BD50`, frees the node via `0x140BB4BD0()->Free(pNode)`, unlinks `*pPrev = pNext`, decrements `nSize` (`+0x10`), and returns `true`.

## Blocker: Unlisted LTCG dropped `rcx` argument on `0x140069FB0`
- `0x140069FB0` is a hash-bucket chain lookup member function whose first parameter (`this` in `rcx`) is never read inside its body; it only uses `rdx` (bucket pointer) and `r8` (key pointer).
- Verified across 193 call sites of `0x140069FB0` in the binary: LTCG dropped the `rcx` setup at call sites (callers either leave `rcx` unset or reuse it as scratch for the bucket index calculation).
- `0x140069FB0` is not currently listed in `build/ltcg_dropped_args.json`.
- With the honest 3-argument member declaration, the candidate matches the original structure except for the single 3-byte `rcx` setup instruction before the call to `0x140069FB0` (shifting the call from `+0x40` to `+0x44`).
- Needs `0x140069FB0` (dropped `rcx`) added to `build/ltcg_dropped_args.json` on the owner side, after which this candidate should match immediately.

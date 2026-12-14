
## 2r-38pl (claude-cloud), 2026-12-14 15:10:34

# 0x140069FB0

Walks a hash chain (next link first, then a string-view key {data, length}) from a link and returns the link that
points at the node whose key equals the by-value string-view key, or the last link. Best source: by-value key, an
explicit null check, the key's data and length copied into locals inside it (that gives the shrink-wrapped saves),
a do/while, and an inline compare `n = min(node, key); r = n ? memcmp(...) : 0; r ? r : (int)(key - node)`.
Remaining: register assignment (original keeps data in r14, length in rbp, the link in rsi) and the original
tests the length difference with `mov eax,ebp; sub eax,edi; je` where ours folds it into `cmp`. Tried a const
reference compare (data reloaded every pass), by-value compare (worse), memcmp intrinsic, int-difference forms.

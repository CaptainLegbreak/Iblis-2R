
## 2r-8hy5 (claude), 2026-12-21 03:15:23Z

# 140C3B520
Clears a chained hash table {count, buckets}: for each bucket, walks the chain, deletes each node's value with
140C3B5D0 (a deleter whose first argument, this, is unused) and frees the node through 140BB4BD0; then frees the
bucket array and clears the pointer. Blocker: the original never sets rcx for the 140C3B5D0 call (LTCG knew the
deleter ignores its this), which source code cannot express without LTCG. Not attempted further.

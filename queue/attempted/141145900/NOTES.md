
## 2r-8hy5 (claude), 2026-12-21 04:14:49Z

# 141145900 — chained hash table Clear (free nodes and values via 141145B90, empty buckets, zero the count)

candidate.cpp matches except one thing: the call to 141145B90 leaves rcx unset in the original (LTCG dropped the
unused pContext argument); ours sets it (`mov rcx, rdi`, 3 bytes; 194 vs 191). 141145B90 is not in
build/ltcg_dropped_args.json. Owner item: add 0x141145B90 parameter 0 there (also unlocks 141145AE0, same call).

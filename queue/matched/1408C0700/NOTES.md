# 1408C0700
Still 2 bytes: 0x1408C13F0 is matched as `void (void* pContext, Holder* pHolder)` and this caller never sets rcx (LTCG dropped the unused first argument). build/ltcg_dropped_args.json has no entry for 0x1408C13F0 yet; with an entry for its argument 0 the current candidate should match. Owner-side tooling.

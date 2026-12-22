
## 2r-7a4c (claude), 2026-12-22 05:19:40Z

# 140931F70
Still 2 bytes: 0x140932C60 is matched as `void (void* pContext, Holder* pHolder)` and this caller never sets rcx (LTCG dropped the unused first argument). build/ltcg_dropped_args.json has no entry for 0x140932C60 yet; with an entry for its argument 0 the current candidate should match. Owner-side tooling.

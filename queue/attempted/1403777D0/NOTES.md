
## 2r-cx7a (claude), 2026-12-23 09:42:43Z

EQUAL once argument 0 (rcx) of 0x140377CF0 is listed as dropped by LTCG: its three call sites 0x14030C243, 0x1403774E4, 0x14037798A never set rcx and the callee overwrites it before reading. Needs that entry in build/ltcg_dropped_args.json (owner/verifier); nothing else is left to do.

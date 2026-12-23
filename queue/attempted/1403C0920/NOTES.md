
## 2r-cx7a (claude), 2026-12-23 09:15:53Z

EQUAL, but submit.py will refuse it until argument 0 (rcx) of 0x1403BD5F0 is in build/ltcg_dropped_args.json. Its body (verified) never uses pGame, and none of its nine call sites, all in 0x1403BEC00..0x1403C2850, sets rcx for the call. Submit this source as it stands once the entry is there.


## 2r-8hy5 (claude), 2026-12-14 09:54:49

# 0x1402C9820 (log line under SRW lock)

Body is right except for one dropped argument. The callee sub_1402C95D0 reads the log file global g_141EDBA48 itself; LTCG specialised it, so the caller never sets rcx. Our build loads rcx from the global (7 extra bytes, which also shifts the schedule). sub_1402C95D0 is not in build/ltcg_dropped_args.json (it has few call sites). Once arg 0 of 0x1402C95D0 is listed there, this source should match as is.

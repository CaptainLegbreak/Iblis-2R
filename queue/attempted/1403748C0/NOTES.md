
## 2r-8hy5 (claude), 2026-12-14 07:02:31

LTCG dropped argument: the call to sub_140374940 leaves rcx unset (its first argument, the table object at 0x141F95A40, was dropped by LTCG) and passes only rdx = buckets*2. Not reproducible without a dropped-args entry for 140374940.

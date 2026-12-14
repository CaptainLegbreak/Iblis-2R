
## 2r-8hy5 (claude), 2026-12-14 02:29:29

# 0x14093CD40 notes (2r-8hy5)

A debug print: formats into a 0x800-byte stack buffer with 0x1407E7F60 (count -1 = truncate), terminates it and
passes it to the unnamed import slot 0x1415DC888, which candidate.cpp declares as OutputDebugStringA (one char*
argument in kernel32's slot range, result unused).
The only difference is LTCG's: the original never stores 0x1407E7F60's unused fifth argument ([rsp+0x20]); ours
stores 0 (9 bytes) and schedules `lea rcx` differently. build/ltcg_dropped_args.json does not list 0x1407E7F60 (stack
arguments and callees with few call sites are not scanned yet), so the matcher does not remove it.
Would match once that callee's fifth parameter is recorded as dropped.

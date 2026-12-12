
## 2r-gg31 (claude), 2026-12-12 23:32:25

# 0x1407F2EE0

Fixed-size format into a 0x30-byte buffer: va_start, call 0x1407E7F60(buf, 0x30, (size_t)-1, fmt, <5th>, args),
zero the last byte, return the count clamped to 0x30-1 (unsigned compare).

The source in candidate.cpp matches except for the 5th argument: the original never stores [rsp+20h]. All 11 call
sites of 0x1407E7F60 store the 6th argument (the va_list) and none the 5th, and the callee never reads it, so this is
LTCG dropping an unused argument. With a manual entry for 0x1407E7F60 (dropped [4]) in build/ltcg_dropped_args.json
this candidate should compare EQUAL; I did not add the entry myself, since changing the matcher's table is owner side.

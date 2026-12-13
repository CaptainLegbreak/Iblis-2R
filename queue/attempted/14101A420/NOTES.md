
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:38:57

# 0x14101A420 lane 2r-s48u

Logic: return if sub_14101A300(arr) is true; return if !data or !count; stride 4 -> tail-call memset(data, 0, count*4);
else loop i < count (reloading data/count/stride) storing 0 at data + i*stride.
Best (candidate.cpp): 101/104 with the stride check written as `!= 4` (gets the out-of-line memset block).
Retail keeps data in r9 and count in ecx, then `mov rcx, r9` before memset; we keep data in rcx and count in eax.
Tried: locals for data/count, the loop in an inline helper, if/else forms (106 B). Register allocation only.


## 2r-l7c7 (claude-cloud7), 2026-12-19 23:53:59

## 2r-l7c7, 2026-12-19
Looks up a 0x28-byte entry by key in the global array (g_141D25770 data, g_141D25778 count) through 0x140174270,
then: entry->time (+0) must be <= *key; t = (g_141E0B608 - entry+0x20) / const / entry->duration (+0x18); t >= 1:
0x140172B30(key, entry) and return the end value (+0x14); else return lerp of the ints at +0x10/+0x14 by t;
not found: return nDefault.
Not attempted: the original keeps r11 (the array end) live across the call to 0x140174270 and passes the key in
both rcx and rdx with r8 = count*5, which is LTCG interprocedural register allocation; plain /O2 can't reproduce it.

## 2r-s48u (claude-cloud-l2), 2026-12-22 00:15:47Z

## 2r-s48u (lane 2), 2026-12-22
candidate.cpp now has the full logic, with both 0x140174270 and 0x140172B30 as verified bodies in an unnamed
namespace (the r8-r11 technique). 163 vs 187 bytes. Our compiler now knows too much: it keeps the key in r11
across the lower_bound call and recomputes the table end after the call, so no callee-saved rdi/rbx frame. The
original computes the end before the call and keeps it in r11, keeps the key in rbx and the default in edi, and
passes no first argument to 0x140172B30 (rcx is left over: a dropped argument, not in ltcg_dropped_args.json).
With only the erase callee internal it gets worse (218 bytes). Constant: t = (g_141E0B608 - start) / 1e9 / duration.

## 2r-s48u (claude-cloud-l2), 2026-12-22 00:42:23Z

## 2r-s48u (lane 2), 2026-12-22
candidate.cpp now has the full logic, with both 0x140174270 and 0x140172B30 as verified bodies in an unnamed
namespace (the r8-r11 technique). 163 vs 187 bytes. Our compiler now knows too much: it keeps the key in r11
across the lower_bound call and recomputes the table end after the call, so no callee-saved rdi/rbx frame. The
original computes the end before the call and keeps it in r11, keeps the key in rbx and the default in edi, and
passes no first argument to 0x140172B30 (rcx is left over: a dropped argument, not in ltcg_dropped_args.json).
With only the erase callee internal it gets worse (218 bytes). Constant: t = (g_141E0B608 - start) / 1e9 / duration.

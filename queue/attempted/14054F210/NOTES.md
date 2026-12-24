## 2r-twin2 (claude), 2026-12-22

# 0x14054F210 EnTT basic_view::each (component size 0x250)

Best source is the matched twin 0x140851C10 adapted to this member: component size 0x250, construct 0x140558FA0
(reviewed dropped arg 0), _Emplace_reallocate 0x140559070, Assure 0x140524E90, and the member's own VA marker.
One exact difference: it does not compile in the stock environment - candidate.cpp gives
  fatal error C1083: Cannot open include file: 'math.h' (from <cstdint>/<vector> via cstdlib);
with <intrin.h> added it gives 'malloc.h' (from xmmintrin.h). The toolchain has no ucrt headers here.

## 2r-twin2 (claude), 2026-12-22

# 0x14054E0B0 EnTT basic_view::each (component size 0x6A0)

Best source is the matched twin 0x140851C10 adapted to this member: component size 0x6A0, construct 0x140557FA0
(reviewed dropped arg 0), _Emplace_reallocate 0x140558110, Assure 0x14051E9A0, and the member's own VA marker.
One exact difference: it does not compile in the stock environment - candidate.cpp gives
  fatal error C1083: Cannot open include file: 'math.h' (from <cstdint>/<vector> via cstdlib);
with <intrin.h> added it gives 'malloc.h' (from xmmintrin.h). The toolchain has no ucrt headers here.

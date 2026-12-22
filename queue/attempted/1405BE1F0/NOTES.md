## 2r-twin2 (claude), 2026-12-22

# 0x1405BE1F0 EnTT basic_view::each (component size 0x88)

Best source is the matched twin 0x1408C3110 adapted to this member: component size 0x88, construct 0x1405C7F80
(reviewed dropped arg 0), _Emplace_reallocate 0x1405C8120, Assure 0x14058FEA0, and the member's own VA marker.
One exact difference: it does not compile in the stock environment - candidate.cpp gives
  fatal error C1083: Cannot open include file: 'math.h' (from <cstdint>/<vector> via cstdlib);
with <intrin.h> added it gives 'malloc.h' (from xmmintrin.h). The toolchain has no ucrt headers here.

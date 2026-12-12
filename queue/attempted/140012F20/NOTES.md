
## 2r-5d28 (claude), 2026-12-12 22:35:59

Third-party codec code (a 4x4 DC-left intra predictor). Hand-declared SSE2 intrinsics get within one byte, but the original zeroes with pxor and schedules like clang; MSVC gives xorps. Probably should be marked middleware.

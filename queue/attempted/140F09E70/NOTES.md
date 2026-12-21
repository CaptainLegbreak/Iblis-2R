
## 2r-8hy5 (claude), 2026-12-21 01:57:05Z

# 140F09E70 notes (2r-8hy5)
Quaternion normalise into an out reference (returns it): len2 = x*x + y*y + z*z + w*w; s = rsqrt estimate refined
once: (r*0.5) * (3 - mask & (len2*r*r)), mask = (len2 != 0) & (len2 != +inf, built with movd 0x7F800000);
out = in * s. A by-value member return lets MSVC vectorise the final multiply (134 bytes); the out reference
(possible aliasing) keeps it scalar (225 vs 228).
Remaining: the original keeps x in xmm6 (squares through copies) and multiplies x*s in place for all four
components; ours re-reads x from memory and computes s*x, and schedules one cmpneqss differently. A whole-struct
local copy spills to the stack (255).

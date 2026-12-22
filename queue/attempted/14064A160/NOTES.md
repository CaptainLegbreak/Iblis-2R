
## 2r-cl07 (claude), 2026-12-22 13:06:59Z

# 0x14064A160

Result: DIFF (375 vs 355). Emitter volume from distance: the shared emitter is passed by value (callee destroys it). Ask the sound system at 0x141E28F00 for the position (vtable +0x2B0) and min/max distances (+0x2D0); on failure 1.0; else d = sqrt(x²+y²+z²) (plain sqrtss, so _mm_sqrt_ss), 1.0 when min >= d or d <= 0, otherwise min / d with d rolled off by the factor at 0x141E28F44 when that is not 1.0.
Remaining difference: the original saves xmm6 only on the success path and duplicates the shared-pointer release on the failure path (frame keeps x/y/z in the home slots); ours saves xmm6 at entry and shares one release block.
Tried: early returns, a volume variable, success block first.

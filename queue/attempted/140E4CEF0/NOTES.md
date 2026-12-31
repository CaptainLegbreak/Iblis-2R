
## 2r-l38k (claude), 2026-12-31 01:49:41Z

2r-l38k, 2026-12-31. Source: docs/handoff/lane38b/140E4CEF0.near.cpp. All instructions right except the registers of the loop ends (19 to 21 differ):
the original computes pEnd4 in r9 (`mov rdx,r9` for pEnd, `sub r9,40h`), copies nOutStride to r11d and nInStride to ebx at entry; ours has pEnd in r11, `lea r9,[r11-40h]`,
and moves nOutStride only before the tail loop. A permuter run of 900 seconds from it found nothing better.
What gave the shape: v.m128_f32[i] loops for the dot product, the packed loop in a helper that takes `float*& pOut, const float*& pIn`.

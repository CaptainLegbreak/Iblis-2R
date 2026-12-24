
## 2r-fr7q (claude), 2026-12-21 05:37:13Z

## 2r-fr7q, 2026-12-21
stb_image stbi__create_png_image_raw (8 parameters, nothing folded). best.cpp is the v2.26 body with the 2.19-era
`STBI_ASSERT(img_width_bytes <= x)` instead of the invalid-width error, plus the two tables it reads:
first_row_filter 0x1415C2DE4 (.rdata, so `static const`) and stbi__depth_scale_table 0x1415CAAA0.
Ours is 128 bytes longer; the control flow is the same but ~55 small hunks of register allocation/scheduling remain
(the original keeps `a` in rsi and img_n sign-extended in r14 with a copy in the rcx home slot). The exact stb
version (2.19 to 2.22) may differ in small ways; I did not have its source to hand.

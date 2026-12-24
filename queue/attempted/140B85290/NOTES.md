
## 2r-fr7q (claude), 2026-12-21 05:20:53Z

## 2r-fr7q, 2026-12-21
This is stb_image_write's stbiw__encode_png_line (older 1.0x form: type 0 handled inside both switches, no memcpy
early-out), with n == 3 at every call (LTCG: the n stack argument is never read) and the static tables firstmap
@0x141C442C8 / mapping @0x141C442E0, flip flag stbi__flip_vertically_on_write @0x141CFC1EC. best.cpp is the
verbatim source. Ours is 1088-1160 bytes vs 900: our compile vectorizes some of the per-filter loops (xmm code) and
unswitches the first 3-pixel loop; the original has no SSE at all and keeps the 3-iteration switch loop. Tried C++
and `// iblis: lang:c`. stb_image_write may have been built with different optimization flags than stb_image (whose
loops are vectorized in the image).


## 2r-fr7q (claude), 2026-12-21 05:03:32Z

## 2r-fr7q, 2026-12-21
stb_image 2.2x load_jpeg_image (is_rgb/app14/jfif handling, YCbCr_to_RGB_kernel @0x4878, resample_row_hv_2_kernel
@0x4880), LTCG-specialized for req_comp 0 (4 parameters, the req_comp checks folded away). resample_row_1 is the
linker-folded 0x140A71C80 (`return in_near`). best.cpp is the verbatim source with `const int req_comp = 0`;
74 bytes long. The main difference: the original computes n (= img_n >= 3 ? 3 : 1) once and keeps it at [rsp+0x30],
while our compile rematerializes it (cmp img_n,3 / cmovge) at each of the six `out += n` loops, plus the matching
register shuffle (r12-r15). Other parts (resample setup, malloc_mad3, cleanup) line up.

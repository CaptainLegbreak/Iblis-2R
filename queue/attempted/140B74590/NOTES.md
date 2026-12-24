
## 2r-fr7q (claude), 2026-12-21 04:37:25Z

## 2r-fr7q, 2026-12-21
stb_image's stbi__load_and_postprocess_8bit (stb_image 2.2x, global stbi__vertically_flip_on_load at 0x141CFBFAC),
with req_comp constant 0 (every caller) and stbi__convert_16_to_8 inlined; source in best.cpp. Blocked on LTCG:
the call to stbi__load_main 0x140B73C50 sets only rcx, rdx, r8, r9 and the 6th argument (&ri at [rsp+0x28]);
req_comp ([rsp+0x20]) and bpc 8 ([rsp+0x30]) are never stored. Needs build/ltcg_dropped_args.json
0x140B73C50 dropped [4, 6] (owner approval; check its other call sites first), then this source should be close.


## 2r-fr7q (claude), 2026-12-21 04:48:54Z

## 2r-fr7q, 2026-12-21
stb_image 2.1x/2.2x stbi__parse_entropy_coded_data, verbatim (stbi__jpeg_reset inlined; full stbi__jpeg layout in
best.cpp: huff_dc @0x8, huff_ac @0x1A48, dequant @0x3488, fast_ac @0x3688, img_mcu_x/y @0x4690, img_comp @0x46A0,
scan_n/order @0x4854, restart_interval/todo @0x4868, idct_block_kernel @0x4870). Same length and instructions as the
original except in the baseline interleaved loop: the original keeps the component pointer in rsi and y-row base in
ebp and computes `mov eax, edx; imul eax, ebp` for w2*y2; ours has them in rbp/esi and does `imul esi, edx`
(one instruction shorter, everything after shifts by 2 bytes). Tried swapping the x2/y2 declarations and three
orderings of the idct address expression.

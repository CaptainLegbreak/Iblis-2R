
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:26:21

# 0x14103D230 notes (lane 4)

SIMD OR of a list of 64-bit masks. best.cpp matches the whole body (element-pointer end, float-count test >= 12,
three accumulators, masked tail from the 16-byte aligned table g_1416D1CF0) except the result: the original has a
0x18 frame and moves the combined vector through the stack (movaps [rsp]; mov rax,[rsp]) where ours stores it with
movq and needs no frame (24 bytes). Tried: union read, _mm_store_ps to an aligned array, pointer cast; all forwarded.


## 2r-7a4c (claude), 2026-12-22 08:48:57Z

# 1400A29A0 draw call with a default-initialised params struct (/GS)

Shape (best.cpp): params struct at rsp+0x20, first member = arg 3; color (16 bytes from g_141823250) at +0x10, scale 1.0f at +0x20, then zero-initialised members up to +0xB0. Calls 1400A2A90(rcx passed through, *arg2, &color, xmm3 = arg4), then copies optional scale (arg 5: {float, bool}), calls 1406639C0(arg2, &params, &color, arg4) and clears the bool.
Member offsets from the original's zero stores (relative to the struct): qword 0x24, word 0x2C, byte 0x2E, 16 at 0x30 (movdqa), 0x40 (float zero reg), 0x50, qword 0x60, byte 0x68, dword 0x6C, 16 at 0x70 (movups), qwords 0x80/0x88, 16 at 0x90, 0xA0 (float zero reg), dword 0xB0.
Our plain-member version (ints/floats arrays) gets the frame and calls right but emits movups everywhere and a different store order (231 vs 229 bytes). __m128 members made it worse (255). The types of the 16-byte members (aligned vector types vs arrays) are the open question; both callees are still open.

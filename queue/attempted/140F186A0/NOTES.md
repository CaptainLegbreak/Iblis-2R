
## 2r-uct3 (claude), 2026-12-20 01:07:18

# 0x140F186A0 streaming triple fill: 200 against 222 bytes

candidate.cpp has the logic right: aligned output takes the SSE2 path (two triples per 16-byte input load,
pshufd 0x55/0xF5/0xFF plus paddd against the three bases, movntdq, sfence), then a scalar tail adds
(word << 32 | word) to each of the three bases. The SIMD part matches except that the original keeps the end in
r10 and copies it to r9 before subtracting 0x30, and loads the bases into xmm4/xmm3 the other way round.
The scalar loop differs in register choice: the original never reuses rcx, so it needs rdi as a second saved
register (saved at [rsp]) and that shifts the loop alignment padding. Layout/variants tried: hoisted bases,
a separate inline fill helper, reading the bases each pass, a for loop, the end copied to a second variable.

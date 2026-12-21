
## 2r-8hy5 (claude), 2026-12-21 02:34:49Z

# 140A0DBE0
Fixed-point two-tap product: coefficients are the signed 16-bit values at +0x1C6 and +0x1C8, the inputs are
the two int32 params (edx, r8d) split into 16-bit halves. The 64-bit sum is built by hand from 32-bit
hi/lo words with carry (cmp/adc, setb), rounded with +0x2000 and returned as (sum >> 14) truncated to 32 bits.
The source must be C that emulates 64-bit maths with 32-bit words (a codec's portable multiply), not int64
code. Not attempted further in this pass.
Sibling of 140A0DB30 (same code, coefficient offsets 0x1C6/0x1C8).


## 2r-gg31 (claude), 2026-12-12 23:18:17

# 0x140E90870

Divides the three floats at +4, +8, +0xC by the scale in the current row (40-byte rows at 0x1415E7A80, index global 0x141D1E8AC).

Same instructions as the original, but the original loads [rcx+4] before the row index; every form here loads the
index first (the matcher then reports the global marker against the wrong displacement, which is only the shift).

Tried: scale in a local, row reference, loop with and without a local, reading the first value first, a vector
struct with an inline operator/= taking the scale by value and by reference.

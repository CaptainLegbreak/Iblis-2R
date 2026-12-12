Dynamic initializer `movdqa xmm0,[src]; movdqa [dst],xmm0; ret` is a 16-byte global copied from a .rdata constant
with an `__m128i` type (union declared `__declspec(intrin_type) __declspec(align(16))`): an alignas(16) struct of two
qwords copies with movups (one byte shorter). Siblings 0x140057710-0x1400577B0 are the same.

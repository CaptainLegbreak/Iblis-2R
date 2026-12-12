Two 16-byte copies loaded with movaps into xmm0 then xmm1 (stored movups) are one assignment of a 32-byte struct of two
alignas(16) Vec4s; two separate member assignments reuse xmm0, and a non-aligned source loads with movups.

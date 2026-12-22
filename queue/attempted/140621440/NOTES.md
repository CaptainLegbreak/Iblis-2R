
## 2r-m14k (claude), 2026-12-22 18:49:00Z

# 0x140621440: same size, 26 bytes, one group of instructions in another place

C++17, two points in an array of a union of three floats and a vector, the iterator's end by value. Left: `movups [rdi+60h] ;
movaps [rsp+30h] ; movss xmm3, [rdi+80h]` stand before the stores of zero at [rcx+20h] and [rcx+30h] in the original and after them
in ours. Tried: the statement orders of the two copies, the zero stores through a constructor and as separate members, the union
against a plain struct, C++14.

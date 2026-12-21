
## 2r-fr7q (claude), 2026-12-21 05:26:08Z

## 2r-fr7q, 2026-12-21
stb_image 2.2x stbi__hdr_load with req_comp 0 folded (4 parameters; req_comp becomes 3); verbatim in best.cpp,
16 bytes short. Main difference: in the inlined stbi__mad4sizes_valid/stbi__malloc_mad4 the original computes
width*height into eax and then width*3*height afresh (`lea ecx,[r14+r14*2]; imul ecx,esi`), ours reuses
width*height*3 (`lea edx,[rcx+rcx*2]`) and the malloc size becomes `(ab*3)*4` instead of `abc*4`; the rest is nop
padding that follows from it. Tried `const int req_comp = 3`.

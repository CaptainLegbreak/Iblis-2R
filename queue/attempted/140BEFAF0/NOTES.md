
## 2r-fr7q (claude), 2026-12-21 04:37:41Z

## 2r-fr7q, 2026-12-21
stb_image's JPEG stbi__build_huffman (stbi__huffman: fast[512], code[256] @0x200, values @0x400, size[257] @0x500,
maxcode[18] @0x604, delta[17] @0x64C). best.cpp is stb's source with `int n = count[i];` hoisted (that is what makes
the size-list loop become a memset like the original). Remaining difference: in the `h->code[k++] = (stbi__uint16)(code++)`
loop the original does `movzx ecx, ax; mov [r8], cx`, ours stores ax directly (3 bytes, shifts everything after).
Tried code as int, `(stbi__uint16)code++`, `(unsigned short)(int)`, `& 0xffff`: no movzx.

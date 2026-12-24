
## 2r-fr7q (claude), 2026-12-21 05:40:35Z

## 2r-fr7q, 2026-12-21
stb_image stbi__parse_png_file, 2.19-era: scan (load) and req_comp (0) folded by LTCG so only z remains; tc[3] not
zero-initialised; IHDR checks each of img_x/img_y against 1<<24 right after reading it; no CRC read after IEND;
invalid_chunk (0x141C442A8) written without the STBI_NO_FAILURE_STRINGS guard; flags stbi__unpremultiply_on_load
0x141CFBFCC, stbi__de_iphone_flag 0x141CFBF0C; stbi_zlib_decode_malloc_guesssize_headerflag/do_zlib inlined
(parse_zlib 0x140B7B0A0 called), CRT realloc 0x1414E8150.
best.cpp is the same size with 70 bytes different: the IEND raw_len guess loads z->depth then multiplies by img_x
(ours the other way; operand order and casts in the source did not change it), and register choice/scheduling in the
inlined expand_png_palette (rbx vs rdi for the source pointer) plus r12/r15 swaps in two loops.

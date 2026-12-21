
## 2r-fr7q (claude), 2026-12-21 05:42:14Z

## 2r-fr7q, 2026-12-21 (not attempted)
stb_image stbi__load_main with the format tests inlined (jpeg: malloc 0x4888 + setup_jpeg 0x140BF47A0 + decode_jpeg_header,
png: check_png_header 0x140BF5E50 then parse_png_file 0x140BF73B0 on a stack stbi__png, bmp/gif/psd/pic/pnm/hdr/tga
tests). Call sites show the loader signatures LTCG kept: bmp_load 0x140BF8870 and psd_load 0x140BFABD0 get 6/7
arguments (req_comp 0 in [rsp+0x20], ri in [rsp+0x28]), gif_load 0x140BFD970 gets 4, load_jpeg_image 0x140BF4820 gets
5 (req_comp 0). Released notes for those loaders are under queue/attempted.

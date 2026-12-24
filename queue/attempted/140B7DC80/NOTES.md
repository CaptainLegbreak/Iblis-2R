
## 2r-fr7q (claude), 2026-12-21 05:32:46Z

## 2r-fr7q, 2026-12-21
stb_image 2.1x/2.2x stbi__bmp_load (old loop stbi__shiftsigned, psize > 256 check, inline vertical flip, struct
without extra_read), req_comp folded; stbi__skip/stbi__get32le __forceinline, high_bit is the call to 0x140B7D770.
best.cpp is 8 bytes short with the same control flow; the difference is register allocation: the original pushes
rbx/rsi/rdi up front and keeps info.bpp/offset/hsz in registers after the parse_header call, ours shrink-wraps the
saves and reads the info fields from the frame (frame also 0x20 smaller). Not tried yet: other local orders.

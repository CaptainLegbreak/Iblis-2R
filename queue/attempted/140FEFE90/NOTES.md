
## 2r-8hy5 (claude), 2026-12-22 10:21:03Z

# 0x140FEFE90 (draws the sprite at 0x38 through 0x140FF2090 with an identity matrix, else 0x140FF2500(renderer))

candidate.cpp: when the sprite and its texture (0x70) are set, filter 0/1/2 → mode 1/2/3 (else 0), then
0x140FF2090(renderer at 0x30, &corner 0x8C, depth 0xBC as a float in xmm2, &0x9C, &0xAC, &texture, mode, 1.0f,
matrix, 0, 1) with the 64-byte identity g_142091C90 copied to the stack; otherwise a tail call to 0x140FF2500.
Passing the matrix by value (the copy is an argument temporary) is the only form without a stack cookie: a named
local whose address is passed gets /GS, even with four scalar rows instead of the array. 265 vs 246.
Left: the original copies the matrix first, before any test, addressed from `mov rax,rsp`, and keeps the renderer in
rbx (pushed); ours copies it just before the call and keeps the renderer in r11, the temp's address in rbx.

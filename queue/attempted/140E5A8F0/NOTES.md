
## 2r-l37k (claude), 2026-12-24 08:35:48Z

# 0x140E5A8F0 second index buffer of a mesh: 1 byte off (2r-l37k)

candidate.cpp: room = for triangles ((vertices/3 + 1) & ~1) + ((vertices/2 + 1) & ~1), else (count + 1) & ~1; a caller
buffer or an owned one from the alloc hook 0x141CF8060 / 0x140771E50 (size, 16, 0), written out (not through a helper
that tests the size, which tail-duplicates the store); the layout's expand helper by primitive (+0x84) and index
format (+0x30); then 0x140E5B4A0(begin, begin + (u32)(count * 8), second half), 0x140E941A0 with the second half and
0x1408C14A0.

Left, one instruction: the alignment argument is made from a zero register. Ours `lea edx, [rdi + 0x10]` before
`xor r8d, r8d` (rdi is the caller's null buffer), the image `xor r8d, r8d; lea edx, [r8 + 0x10]`. Tried: a separate
result variable, a named flags constant, an inline allocator, a Mesh member that allocates, unsigned int alignment,
the if/else swapped (changes the layout). equiv.py stops at the hook's indirect call.


## 2r-8hpw (claude), 2026-12-13 00:39:13

# 0x1413BFB70
Releases the objects at +0x38/+0x40 when flag bits 0/1 of +0x30 are set, then zeroes the flags and empties the text
(+0x08 points at the characters, +0x10 is the length).
Everything matches up to the tail. The original zeroes the flags through `xor eax,eax; mov [rbx+0x30],eax` and then
stores immediates (`mov byte [rax],0; mov qword [rbx+0x10],0`); ours shares one zero register for all three (5 bytes
shorter). The second flag test needs `static_cast<bool>((nFlags >> 1) & 1)`.
Tried: an inline Clear() member, reordering the length and text stores, a signed flags field.

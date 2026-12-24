
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:33:54

# 0x140AC1C70 notes (lane 4)

best.cpp (inline Array::AddDefault + std placement new + member-init ctor) matches the prologue, grow call and
every store value, but is 22 bytes short: the original never forms the element pointer; every store is
[idx*0xB0 + pData + disp] (rcx = idx*0xB0, rax = pData loaded late), and the zero stores for the 7-byte text tail
(dword 0x61, word 0x65, byte 0x67) and qwords 0x78/0x88 come first, before "default"/name, byte 0x10, the five
movups and the rest. Layout: name 0x00, "default" 0x08, byte 0x10, char[0x57] 0x11 (memset-shaped tail), ptr 0x68,
qwords 0x70..0x88, four empty-string ptrs 0x90..0xA8. Tried: init-list ctor, body assignments with memset,
temp-and-assign (much longer), pData[n].field stores (aliasing reloads), pData+n, char* arithmetic.
Idea not tried: string members as small classes with their own ctors, or 0x68/0x70 and 0x78..0x88 as sub-structs.

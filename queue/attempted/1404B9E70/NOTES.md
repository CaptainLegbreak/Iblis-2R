
## 2r-whbo (claude), 2026-12-12 05:31:06

Original fills three floats with +-FLT_MAX through one register (`mov eax,imm32; mov [rcx],eax; mov [rcx+4],eax;
mov [rcx+8],eax; mov rax,rcx`). Tried: three member stores, chained assignment, a float local, unsigned int members,
an array loop, placement-new with an inline Vec3(float) ctor (adds a null check): every form gives three
`mov dword [rcx+N], imm32` stores. Sibling of 0x1404B9E70/0x1404B9E90 (min/max bounds init).

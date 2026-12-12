
## 2r-whbo (claude), 2026-12-12 06:19:08

Buffer reset: [0x38]=0 (rdx), [0x30]=0 (dword from a separate xor eax), *[0x8]=0 (byte), [0x10]=0. The original loads
[rcx+8] after the first two stores and uses two zero registers; ours hoists the load and shares one zero. Probably two
inlined member functions (a state reset, then a string clear). Tried int and float for the dword at 0x30.

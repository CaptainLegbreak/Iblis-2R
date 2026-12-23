
## 2r-l22d (claude), 2026-12-23 15:33:21Z

Best source: b0.cpp (score 2.55): four instructions, one register. At +0x20B the image has `cvttss2si eax, [path+84h]; movzx eax, al;
movzx eax, [rax+table 0x141728C80]`, ours `movzx ecx, al` and so rcx for the index. Everything else is equal. The same inline helper is in two
client functions, at 0x1401C66A4 and 0x1401C86A4, with the same registers, and in no recorded function. Tried: about 150 forms of the helper
(casts, masks, locals, by-value and out-parameter helpers, static table) and 1,900 permuter edits.
D2MissileStrc needs default values on +0x78, +0x8C and +0x90 and a memset later: that gives the three early zero stores.

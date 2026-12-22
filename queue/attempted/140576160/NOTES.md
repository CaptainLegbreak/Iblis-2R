
## 2r-l13k (claude-lane13), 2026-12-22 08:27:38Z

Swap-and-pop of a 0x20-byte element {pointer released by 0x14091C340; 12-byte vector copied as movsd + mov (xmm0, ebp); two ints}.
v1.cpp (12-byte `struct {float x,y,z}`) gives the image's registers and the spill of xmm0; what is left:
- the image spills xmm0 to a local at [rsp+0x20] (sub rsp,0x30, rbp/rsi pushed), ours to the home slot [rsp+0x40] (sub rsp,0x20, rbp/rsi in homes)
- the image clears the last element's pointer and adds pFirst right after the first load, ours after all loads
- the end is duplicated in the image (add [mem],-0x20 on one path, add rax/-store on the other); ours has one end
Tried: separate double/struct{float,float}/ints, a 20-byte payload struct (movups), initialiser list, --pLast first, a slot reference, 960 variants by perm.py.

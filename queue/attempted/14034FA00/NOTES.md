
## 2r-uct3 (claude), 2026-12-19 23:28:34

# 0x14034FA00

17-byte client packet handler (neighbour 0x14034FAA0 is the 13-byte one): D2_ASSERT(nSize == 0x11), copy the packet to
the stack (the copy draws the /GS cookie), look the unit up with 0x1403C3C30(client, id at +1), then
0x1403C0DE0(game, client, unit, dwords at +5, +9, +0xD); the `cmp eax,1; cmove eax,ecx` tail is `if (n == 1) return 1;`.

candidate.cpp (byte-array copy) gets the cookie and the call sequence. Left, 176 vs 160 after the dropped assert string:
- ours forwards the unit id out of xmm0 (`movq rdx,xmm0; shr rdx,8`); the original reloads it from the stack copy
  (`mov edx,[rsp+0x31]`);
- the original pushes rbx and rdi; ours saves rbx in r9's home;
- the order of the three dword reloads after the first call differs.
Tried a packed-struct copy, a byte-array memcpy, a union, and a named unit-id local with an unsigned size.

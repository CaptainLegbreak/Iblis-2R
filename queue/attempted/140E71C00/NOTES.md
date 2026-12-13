
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:29:40

# 0x140E71C00 (lane 7, chat 2r-l7c7)

Wrapper: calls the callee with (ctx, (long long)nIndex, arg3, arg4, arg5, (long long)nValue, 8, &nValue, 0, 0), writes nValue to *pOut and returns nValue - (r*r >> 6). Everything matches except the first load: the original reads nValue as movsxd rax,[rsp+0x88] (8 bytes), ours as [r11+0x30] (4 bytes), so ours is 4 bytes short. Tried: int 6th callee param, a pointer local for &nValue, int index param. Twin of 0x140E71B90/0x140E71C00.

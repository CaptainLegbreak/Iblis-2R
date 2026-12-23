
## 2r-l26c (claude), 2026-12-23 15:05:47Z

## 2r-l26c, 2026-12-23: three moves off, size right
Everything is equal but one block: the frame setter before the last return. The image schedules `movzx ecx,[rbx+4Ch]; mov eax,[rbx+64h]; shl esi,8; add ecx,esi; sar eax,8; inc eax; mov [rbx+4Ch],ecx; shl eax,8; mov
[rbx+64h],eax; mov [rbx+50h],ecx`, this source puts the +64h chain first. `* 256` (not `<< 8`) is what keeps `sar; inc; shl`. Written as `(long long)... << 8` the order is right but the three become `and; add`.
About 150 forms tried (order of the three stores, pointer copies, 64-bit steps, a fixed-point class). The call of 0x1404739D0 leaves rcx: its argument 0 is unused (asked for in docs/handoff/verifier-requests.md).

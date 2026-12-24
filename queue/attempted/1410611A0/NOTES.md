
## 2r-whbo (claude), 2026-12-12 06:14:58

Zeroing init {int @0, 8 bytes @4, int @0xC}, returns this. The original stores [rcx] with an immediate 0
(`mov dword [rcx],0`) but uses eax for the rest; ours reuses eax for all three. Tried int/float at 0, pack(4)
with long long at 4, base-class split. Likely an inlined base constructor or a different statement shape.

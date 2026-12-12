// Written by port/gen3.py from the disassembly.

void sub_000000014073E8F0(void* p1, void* p2);   // 0x000000014073E8F0
extern void* g_0000000141EF8438;   // 0x0000000141EF8438
extern void* g_0000000141EF8448;   // 0x0000000141EF8448

// 0x000000014073F6A0
void** sub_000000014073F6A0(void* p1, void** pOut)
{
    sub_000000014073E8F0(p1, pOut);
    pOut[0] = g_0000000141EF8438;
    pOut[1] = g_0000000141EF8448;
    return pOut;
}

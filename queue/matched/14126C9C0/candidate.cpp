// Written by port/gen3.py from the disassembly.

void sub_0000000141269F20(void* p1, void* p2);   // 0x0000000141269F20
extern void* g_0000000141F67810;   // 0x0000000141F67810
extern void* g_0000000141F677C8;   // 0x0000000141F677C8

// 0x000000014126C9C0
void** sub_000000014126C9C0(void* p1, void** pOut)
{
    sub_0000000141269F20(p1, pOut);
    pOut[0] = g_0000000141F67810;
    pOut[1] = g_0000000141F677C8;
    return pOut;
}

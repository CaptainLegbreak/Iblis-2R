// Written by port/gen3.py from the disassembly.

void sub_00000001412B66A0(void* p1, void* p2);   // 0x00000001412B66A0
extern void* g_0000000141F67DF0;   // 0x0000000141F67DF0
extern void* g_0000000141F67E00;   // 0x0000000141F67E00

// 0x00000001412B6FF0
void** sub_00000001412B6FF0(void* p1, void** pOut)
{
    sub_00000001412B66A0(p1, pOut);
    pOut[0] = g_0000000141F67DF0;
    pOut[1] = g_0000000141F67E00;
    return pOut;
}

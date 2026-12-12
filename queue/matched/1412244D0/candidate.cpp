// Written by port/gen3.py from the disassembly.

void sub_0000000141223850(void* p1, void* p2);   // 0x0000000141223850
extern void* g_0000000141F67220;   // 0x0000000141F67220
extern void* g_0000000141F67230;   // 0x0000000141F67230

// 0x00000001412244D0
void** sub_00000001412244D0(void* p1, void** pOut)
{
    sub_0000000141223850(p1, pOut);
    pOut[0] = g_0000000141F67220;
    pOut[1] = g_0000000141F67230;
    return pOut;
}

// Written by port/gen3.py from the disassembly.

void sub_00000001412B7E70(void* p1, void* p2);   // 0x00000001412B7E70
extern void* g_0000000141F67E28;   // 0x0000000141F67E28
extern void* g_0000000141F67E20;   // 0x0000000141F67E20

// 0x00000001412B87E0
void** sub_00000001412B87E0(void* p1, void** pOut)
{
    sub_00000001412B7E70(p1, pOut);
    pOut[0] = g_0000000141F67E28;
    pOut[1] = g_0000000141F67E20;
    return pOut;
}

// Written by port/gen3.py from the disassembly.

void sub_00000001412B7E70(void* p1, void* p2);   // 0x00000001412B7E70
extern void* g_0000000141F67E18;   // 0x0000000141F67E18
extern void* g_0000000141F67E08;   // 0x0000000141F67E08

// 0x00000001412B8B90
void** sub_00000001412B8B90(void* p1, void** pOut)
{
    sub_00000001412B7E70(p1, pOut);
    pOut[0] = g_0000000141F67E18;
    pOut[1] = g_0000000141F67E08;
    return pOut;
}

// Written by port/gen3.py from the disassembly.

void sub_00000001412B2E60(void* p1, void* p2);   // 0x00000001412B2E60
extern void* g_0000000141F67DC8;   // 0x0000000141F67DC8
extern void* g_0000000141F67DE8;   // 0x0000000141F67DE8

// 0x00000001412B4460
void** sub_00000001412B4460(void* p1, void** pOut)
{
    sub_00000001412B2E60(p1, pOut);
    pOut[0] = g_0000000141F67DC8;
    pOut[1] = g_0000000141F67DE8;
    return pOut;
}

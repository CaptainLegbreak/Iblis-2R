// Written by port/gen3.py from the disassembly.

void sub_0000000141250670(void* p1, void* p2);   // 0x0000000141250670
extern void* g_0000000141F67580;   // 0x0000000141F67580
extern void* g_0000000141F675A0;   // 0x0000000141F675A0

// 0x00000001412515F0
void** sub_00000001412515F0(void* p1, void** pOut)
{
    sub_0000000141250670(p1, pOut);
    pOut[0] = g_0000000141F67580;
    pOut[1] = g_0000000141F675A0;
    return pOut;
}

// Written by port/gen3.py from the disassembly.

void sub_00000001412AFBB0(void* p1, void* p2);   // 0x00000001412AFBB0
extern void* g_0000000141F67DA8;   // 0x0000000141F67DA8
extern void* g_0000000141F67DB0;   // 0x0000000141F67DB0

// 0x00000001412B0520
void** sub_00000001412B0520(void* p1, void** pOut)
{
    sub_00000001412AFBB0(p1, pOut);
    pOut[0] = g_0000000141F67DA8;
    pOut[1] = g_0000000141F67DB0;
    return pOut;
}

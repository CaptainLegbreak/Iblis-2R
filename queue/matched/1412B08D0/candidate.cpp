// Written by port/gen3.py from the disassembly.

void sub_00000001412AFBB0(void* p1, void* p2);   // 0x00000001412AFBB0
extern void* g_0000000141F67DC0;   // 0x0000000141F67DC0
extern void* g_0000000141F67DA0;   // 0x0000000141F67DA0

// 0x00000001412B08D0
void** sub_00000001412B08D0(void* p1, void** pOut)
{
    sub_00000001412AFBB0(p1, pOut);
    pOut[0] = g_0000000141F67DC0;
    pOut[1] = g_0000000141F67DA0;
    return pOut;
}

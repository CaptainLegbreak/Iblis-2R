// Written by port/gen3.py from the disassembly.

void sub_0000000141262CB0(void* p1, void* p2);   // 0x0000000141262CB0
extern void* g_0000000141F67788;   // 0x0000000141F67788
extern void* g_0000000141F67770;   // 0x0000000141F67770

// 0x00000001412653D0
void** sub_00000001412653D0(void* p1, void** pOut)
{
    sub_0000000141262CB0(p1, pOut);
    pOut[0] = g_0000000141F67788;
    pOut[1] = g_0000000141F67770;
    return pOut;
}

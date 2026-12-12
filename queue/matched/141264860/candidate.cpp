// Written by port/gen3.py from the disassembly.

void sub_0000000141262CB0(void* p1, void* p2);   // 0x0000000141262CB0
extern void* g_0000000141F67780;   // 0x0000000141F67780
extern void* g_0000000141F67778;   // 0x0000000141F67778

// 0x0000000141264860
void** sub_0000000141264860(void* p1, void** pOut)
{
    sub_0000000141262CB0(p1, pOut);
    pOut[0] = g_0000000141F67780;
    pOut[1] = g_0000000141F67778;
    return pOut;
}

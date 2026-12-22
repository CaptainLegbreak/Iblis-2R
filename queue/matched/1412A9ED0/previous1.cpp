// Written by port/gen3.py from the disassembly.

void sub_00000001412A8480(void* p1, void* p2);   // 0x00000001412A8480
extern void* g_0000000141F67D58;   // 0x0000000141F67D58
extern void* g_0000000141F67D28;   // 0x0000000141F67D28

// 0x00000001412A9ED0
void** sub_00000001412A9ED0(void* p1, void** pOut)
{
    sub_00000001412A8480(p1, pOut);
    pOut[0] = g_0000000141F67D58;
    pOut[1] = g_0000000141F67D28;
    return pOut;
}

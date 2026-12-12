// Written by port/gen3.py from the disassembly.

void sub_0000000141226970(void* p1, void* p2);   // 0x0000000141226970
extern void* g_0000000141F67250;   // 0x0000000141F67250
extern void* g_0000000141F67248;   // 0x0000000141F67248

// 0x00000001412279C0
void** sub_00000001412279C0(void* p1, void** pOut)
{
    sub_0000000141226970(p1, pOut);
    pOut[0] = g_0000000141F67250;
    pOut[1] = g_0000000141F67248;
    return pOut;
}

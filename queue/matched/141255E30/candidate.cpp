// Written by port/gen3.py from the disassembly.

void sub_0000000141252B10(void* p1, void* p2);   // 0x0000000141252B10
extern void* g_0000000141F675F8;   // 0x0000000141F675F8
extern void* g_0000000141F675F0;   // 0x0000000141F675F0

// 0x0000000141255E30
void** sub_0000000141255E30(void* p1, void** pOut)
{
    sub_0000000141252B10(p1, pOut);
    pOut[0] = g_0000000141F675F8;
    pOut[1] = g_0000000141F675F0;
    return pOut;
}

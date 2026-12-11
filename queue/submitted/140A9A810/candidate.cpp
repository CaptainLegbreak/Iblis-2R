// Written by port/gen3.py from the disassembly.

void sub_0000000140A94E40(void* p1, void* p2);   // 0x0000000140A94E40
extern void* g_0000000141F25BC8;   // 0x0000000141F25BC8
extern void* g_0000000141F25C20;   // 0x0000000141F25C20

// 0x0000000140A9A810
void** sub_0000000140A9A810(void* p1, void** pOut)
{
    sub_0000000140A94E40(p1, pOut);
    pOut[0] = g_0000000141F25BC8;
    pOut[1] = g_0000000141F25C20;
    return pOut;
}

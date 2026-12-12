// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66360;   // 0x0000000141F66360
extern void* g_0000000141F66460;   // 0x0000000141F66460

// 0x000000014118D4C0
void** sub_000000014118D4C0(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66360;
    pOut[1] = g_0000000141F66460;
    return pOut;
}

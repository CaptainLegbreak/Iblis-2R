// Accessor shape read from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66398;   // 0x0000000141F66398
extern void* g_0000000141F66448;   // 0x0000000141F66448

// 0x000000014118CFA0
void** sub_000000014118CFA0(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66398;
    pOut[1] = g_0000000141F66448;
    return pOut;
}

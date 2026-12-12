// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66418;   // 0x0000000141F66418
extern void* g_0000000141F66420;   // 0x0000000141F66420

// 0x000000014118A4B0
void** sub_000000014118A4B0(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66418;
    pOut[1] = g_0000000141F66420;
    return pOut;
}

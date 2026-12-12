// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F662C0;   // 0x0000000141F662C0
extern void* g_0000000141F663F0;   // 0x0000000141F663F0

// 0x000000014117EB70
void** sub_000000014117EB70(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F662C0;
    pOut[1] = g_0000000141F663F0;
    return pOut;
}

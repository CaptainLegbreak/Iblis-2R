// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66430;   // 0x0000000141F66430
extern void* g_0000000141F66290;   // 0x0000000141F66290

// 0x0000000141175970
void** sub_0000000141175970(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66430;
    pOut[1] = g_0000000141F66290;
    return pOut;
}

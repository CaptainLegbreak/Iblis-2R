// Written by port/gen3.py from the disassembly.

void sub_000000014119B460(void* p1, void* p2);   // 0x000000014119B460
extern void* g_0000000141F66610;   // 0x0000000141F66610
extern void* g_0000000141F665D8;   // 0x0000000141F665D8

// 0x00000001411A8AF0
void** sub_00000001411A8AF0(void* p1, void** pOut)
{
    sub_000000014119B460(p1, pOut);
    pOut[0] = g_0000000141F66610;
    pOut[1] = g_0000000141F665D8;
    return pOut;
}

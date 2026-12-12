// Written by port/gen3.py from the disassembly.

void sub_000000014119B460(void* p1, void* p2);   // 0x000000014119B460
extern void* g_0000000141F666D0;   // 0x0000000141F666D0
extern void* g_0000000141F66608;   // 0x0000000141F66608

// 0x00000001411A1E00
void** sub_00000001411A1E00(void* p1, void** pOut)
{
    sub_000000014119B460(p1, pOut);
    pOut[0] = g_0000000141F666D0;
    pOut[1] = g_0000000141F66608;
    return pOut;
}
